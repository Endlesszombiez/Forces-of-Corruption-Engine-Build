#pragma once

// Lua 5.0.2 as linked into StarWarsG.exe ("$Lua: Lua 5.0.2 Copyright (C) 1994-2004
// Tecgraf, PUC-Rio $" at 0x1408fcf80), built for x64 with lua_Number = double.
// The layouts follow the stock 5.0.2 headers (lobject.h, lstate.h, ldo.c, llex.h,
// lparser.h, lzio.h) except where Petroglyph changed them; every change is marked
// "Petroglyph" and is confirmed by the allocation sizes in the original:
//   lua_State 0xd0 (stock 0xa0): three save-game object registries between l_G and ci.
//   global_State 0x188: registries of every Proto, C closure and thread (used by the
//     save-game persistence code) inserted after buff, and file hooks after
//     _defaultmeta.
//   CClosure: an int registry index between f and upvalue (closures are shared:
//     luaF_newCclosure first looks for an existing one with the same f/nupvalues).
//   Proto: an int registry index in the padding after lineDefined.
// Original source names are used for types and fields (lowercase, as in Lua).

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>

namespace lua50 {

using lu_byte = std::uint8_t;
using lu_hash = std::uint32_t;
using lu_mem = std::uint32_t;  // unsigned long on Win64
using ls_nstr = std::int32_t;
using Instruction = std::uint32_t;
using lua_Number = double;

struct lua_State;
struct global_State;
struct GCObject;
struct Table;
struct Proto;
struct UpVal;
struct TString;
union Closure;

using lua_CFunction = int (*)(lua_State*);
using lua_Chunkreader = const char* (*)(lua_State*, void*, std::size_t*);
using lua_Chunkwriter = int (*)(lua_State*, const void*, std::size_t, void*);

// Type tags (lua.h) and the internal ones (lobject.h).
enum : int {
    LUA_TNONE = -1,
    LUA_TNIL = 0,
    LUA_TBOOLEAN = 1,
    LUA_TLIGHTUSERDATA = 2,
    LUA_TNUMBER = 3,
    LUA_TSTRING = 4,
    LUA_TTABLE = 5,
    LUA_TFUNCTION = 6,
    LUA_TUSERDATA = 7,
    LUA_TTHREAD = 8,
    LUA_TPROTO = 9,
    LUA_TUPVAL = 10,
};

// Status codes (lua.h).
enum : int { LUA_ERRRUN = 1, LUA_ERRFILE = 2, LUA_ERRSYNTAX = 3, LUA_ERRMEM = 4, LUA_ERRERR = 5 };

// Pseudo-indices (lua.h).
constexpr int LUA_REGISTRYINDEX = -10000;
constexpr int LUA_GLOBALSINDEX = -10001;

union Value {
    GCObject* gc;
    void* p;
    lua_Number n;
    int b;
};

struct TObject {
    int tt;
    Value value;
};
static_assert(sizeof(TObject) == 0x10 && offsetof(TObject, value) == 8);
using StkId = TObject*;

// CommonHeader: GCObject *next; lu_byte tt; lu_byte marked.
struct GCheader {
    GCObject* next;
    lu_byte tt;
    lu_byte marked;
};
static_assert(sizeof(GCheader) == 0x10);

struct TString {
    GCObject* next;
    lu_byte tt;
    lu_byte marked;
    lu_byte reserved;
    lu_hash hash;
    std::size_t len;
    // char data[len + 1] follows (getstr(ts) == (char*)(ts + 1)).
};
static_assert(offsetof(TString, hash) == 0xc && offsetof(TString, len) == 0x10 && sizeof(TString) == 0x18);
inline char* getstr(TString* ts) { return reinterpret_cast<char*>(ts + 1); }

struct Udata {
    GCObject* next;
    lu_byte tt;
    lu_byte marked;
    Table* metatable;
    std::size_t len;
    // user data follows
};
static_assert(offsetof(Udata, metatable) == 0x10 && sizeof(Udata) == 0x20);

struct LocVar {
    TString* varname;
    int startpc;
    int endpc;
};
static_assert(sizeof(LocVar) == 0x10);

struct Proto {
    GCObject* next;
    lu_byte tt;
    lu_byte marked;
    TObject* k;
    Instruction* code;
    Proto** p;
    int* lineinfo;
    LocVar* locvars;
    TString** upvalues;
    TString* source;
    int sizeupvalues;
    int sizek;
    int sizecode;
    int sizelineinfo;
    int sizep;
    int sizelocvars;
    int lineDefined;
    int index;  // Petroglyph: 1-based slot in global_State::protos (stock padding)
    GCObject* gclist;
    lu_byte nups;
    lu_byte numparams;
    lu_byte is_vararg;
    lu_byte maxstacksize;
};
static_assert(offsetof(Proto, sizeupvalues) == 0x48 && offsetof(Proto, index) == 0x64 && offsetof(Proto, gclist) == 0x68 &&
              offsetof(Proto, nups) == 0x70 && sizeof(Proto) == 0x78);

struct UpVal {
    GCObject* next;
    lu_byte tt;
    lu_byte marked;
    TObject* v;
    TObject value;
};
static_assert(offsetof(UpVal, v) == 0x10 && offsetof(UpVal, value) == 0x18 && sizeof(UpVal) == 0x28);

struct CClosure {
    GCObject* next;
    lu_byte tt;
    lu_byte marked;
    lu_byte isC;
    lu_byte nupvalues;
    GCObject* gclist;
    lua_CFunction f;
    int index;  // Petroglyph: 1-based slot in global_State::cclosures
    TObject upvalue[1];
};
static_assert(offsetof(CClosure, f) == 0x18 && offsetof(CClosure, index) == 0x20 && offsetof(CClosure, upvalue) == 0x28);

struct LClosure {
    GCObject* next;
    lu_byte tt;
    lu_byte marked;
    lu_byte isC;
    lu_byte nupvalues;
    GCObject* gclist;
    Proto* p;
    TObject g;  // global table for this closure
    UpVal* upvals[1];
};
static_assert(offsetof(LClosure, p) == 0x18 && offsetof(LClosure, g) == 0x20 && offsetof(LClosure, upvals) == 0x30);

union Closure {
    CClosure c;
    LClosure l;
};

// sizeCclosure / sizeLclosure as allocated by luaF_newCclosure (0x1407ba280) and
// luaF_newLclosure (0x1407ba3c0).
constexpr int sizeCclosure(int n) { return 0x28 + 0x10 * n; }
constexpr int sizeLclosure(int n) { return 0x30 + 8 * n; }

struct Node {
    TObject i_key;
    TObject i_val;
    Node* next;
};
static_assert(sizeof(Node) == 0x28);

struct Table {
    GCObject* next;
    lu_byte tt;
    lu_byte marked;
    lu_byte flags;  // 1 << p means tagmethod(p) is not present
    lu_byte lsizenode;
    Table* metatable;
    TObject* array;
    Node* node;
    Node* firstfree;
    GCObject* gclist;
    int sizearray;
};
static_assert(offsetof(Table, metatable) == 0x10 && offsetof(Table, sizearray) == 0x38 && sizeof(Table) == 0x40);

union GCObjectUnion;
struct GCObject {
    GCheader gch;
};

struct CallInfo {
    StkId base;
    StkId top;
    int state;  // CI_C 1, CI_HASFRAME 2, CI_CALLING 4, CI_SAVEDPC 8, CI_YIELD 16
    const Instruction* savedpc;  // u.l.savedpc
    const Instruction** pc;  // u.l.pc
    int tailcalls;  // u.l.tailcalls
};
static_assert(offsetof(CallInfo, state) == 0x10 && offsetof(CallInfo, savedpc) == 0x18 && offsetof(CallInfo, tailcalls) == 0x28 &&
              sizeof(CallInfo) == 0x30);
enum : int { CI_C = 1, CI_HASFRAME = 2, CI_CALLING = 4, CI_SAVEDPC = 8, CI_YIELD = 16 };

struct stringtable {
    GCObject** hash;
    ls_nstr nuse;
    int size;
};
static_assert(sizeof(stringtable) == 0x10);

struct Mbuffer {
    char* buffer;
    std::size_t size;
};

using lua_Hook = void (*)(lua_State*, struct lua_Debug*);

// Petroglyph {array, count, capacity} registry (1-based indices; 0 = not found).
template <class T>
struct ObjectRegistry {
    T** array;
    int count;
    int capacity;
};
static_assert(sizeof(ObjectRegistry<void>) == 0x10);

// Petroglyph file hooks used by lauxlib's loaders (installed by 0x1407cead0).
struct LuaFileHooks {
    void* open;  // 0x1407cedd0 by default
    void* close;  // 0x1407cdbe0
    void* reader;  // 0x1407cee50
    void* reserved_18;
    void* peek;  // 0x1407cee30
    void* message;  // 0x1407cdcd0
    lua_State* alloc_state;  // the main thread; the hooks allocate through it
    void* reserved_38;
};
static_assert(sizeof(LuaFileHooks) == 0x40);

struct lua_State {
    GCObject* next;
    lu_byte tt;
    lu_byte marked;
    StkId top;
    StkId base;
    global_State* l_G;
    // Petroglyph: per-state registries of the objects written by the save-game
    // writer (src/game/lua/lua_q), searched by 0x1407bfca0/0x1407bfce0/0x1407bf870
    // and grown by 0x1407c03d0/0x1407c0460/0x1407bfc10.
    ObjectRegistry<Table> save_metatables;
    ObjectRegistry<Table> save_tables;
    ObjectRegistry<void> save_userdata;
    CallInfo* ci;
    StkId stack_last;
    StkId stack;
    int stacksize;
    CallInfo* end_ci;
    CallInfo* base_ci;
    unsigned short size_ci;
    unsigned short nCcalls;
    lu_byte hookmask;
    lu_byte allowhook;
    lu_byte hookinit;
    int basehookcount;
    int hookcount;
    lua_Hook hook;
    TObject _gt;  // table of globals
    GCObject* openupval;
    GCObject* gclist;
    struct lua_longjmp* errorJmp;
    std::ptrdiff_t errfunc;
};
static_assert(offsetof(lua_State, top) == 0x10 && offsetof(lua_State, l_G) == 0x20 && offsetof(lua_State, ci) == 0x58 &&
              offsetof(lua_State, stack) == 0x68 && offsetof(lua_State, base_ci) == 0x80 && offsetof(lua_State, size_ci) == 0x88 &&
              offsetof(lua_State, hookmask) == 0x8c && offsetof(lua_State, hook) == 0x98 && offsetof(lua_State, _gt) == 0xa0 &&
              offsetof(lua_State, openupval) == 0xb0 && offsetof(lua_State, errorJmp) == 0xc0 && sizeof(lua_State) == 0xd0);

constexpr int TM_N = 15;  // index newindex gc mode eq add sub mul div pow unm lt le concat call

struct global_State {
    stringtable strt;
    GCObject* rootgc;
    GCObject* rootudata;
    GCObject* tmudata;
    Mbuffer buff;
    // Petroglyph registries (array, count, capacity), indexed by the 1-based
    // Proto::index / CClosure::index; a freed object leaves a null slot.
    Proto** protos;
    int nprotos;
    int sizeprotos;
    CClosure** cclosures;
    int ncclosures;
    int sizecclosures;
    lua_State** threads;
    int nthreads;
    int sizethreads;
    int petroglyph_68;  // zeroed by f_luaopen; not identified yet
    int petroglyph_6c;
    lu_mem GCthreshold;
    lu_mem nblocks;
    lua_CFunction panic;
    TObject _registry;
    TObject _defaultmeta;
    LuaFileHooks filehooks;  // Petroglyph
    lua_State* mainthread;
    Node dummynode[1];
    TString* tmname[TM_N];
};
static_assert(offsetof(global_State, buff) == 0x28 && offsetof(global_State, protos) == 0x38 &&
              offsetof(global_State, cclosures) == 0x48 && offsetof(global_State, threads) == 0x58 &&
              offsetof(global_State, GCthreshold) == 0x70 && offsetof(global_State, nblocks) == 0x74 &&
              offsetof(global_State, panic) == 0x78 && offsetof(global_State, _registry) == 0x80 &&
              offsetof(global_State, _defaultmeta) == 0x90 && offsetof(global_State, mainthread) == 0xe0 &&
              offsetof(global_State, dummynode) == 0xe8 && offsetof(global_State, tmname) == 0x110 &&
              sizeof(global_State) == 0x188);

// ldo.c's error recovery point; b is an MSVC x64 jmp_buf (16-byte aligned, 256 bytes).
struct alignas(16) lua_longjmp {
    lua_longjmp* previous;
    alignas(16) std::uint8_t b[0x100];
    volatile int status;
};
static_assert(offsetof(lua_longjmp, b) == 0x10 && offsetof(lua_longjmp, status) == 0x110);

// lzio.h
struct ZIO {
    std::size_t n;  // bytes still unread
    const char* p;  // current position in buffer
    lua_Chunkreader reader;
    void* data;
    const char* name;
};
static_assert(sizeof(ZIO) == 0x28);

// llex.h
union SemInfo {
    lua_Number r;
    TString* ts;
};
struct Token {
    int token;
    SemInfo seminfo;
};
static_assert(sizeof(Token) == 0x10);

struct FuncState;
struct LexState {
    int current;
    int linenumber;
    int lastline;
    Token t;
    Token lookahead;
    FuncState* fs;
    lua_State* L;
    ZIO* z;
    Mbuffer* buff;
    TString* source;
    int nestlevel;
};
static_assert(offsetof(LexState, t) == 0x10 && offsetof(LexState, fs) == 0x30 && offsetof(LexState, nestlevel) == 0x58);

// lparser.h / lcode.h
enum expkind : int {
    VVOID, VNIL, VTRUE, VFALSE, VK, VLOCAL, VUPVAL, VGLOBAL, VINDEXED, VJMP, VRELOCABLE, VNONRELOC, VCALL
};
struct expdesc {
    expkind k;
    int info, aux;
    int t;  // patch list of `exit when true'
    int f;  // patch list of `exit when false'
};
static_assert(sizeof(expdesc) == 0x14);

constexpr int MAXUPVALUES = 32;
constexpr int MAXVARS = 200;

struct BlockCnt;
struct FuncState {
    Proto* f;
    Table* h;  // table to find (and reuse) elements in `k'
    FuncState* prev;
    LexState* ls;
    lua_State* L;
    BlockCnt* bl;
    int pc;
    int lasttarget;
    int jpc;
    int freereg;
    int nk;
    int np;
    int nlocvars;
    int nactvar;
    expdesc upvalues[MAXUPVALUES];
    int actvar[MAXVARS];
};
// The stock layout; workers confirm the offsets against lparser/lcode code before relying on them.
static_assert(offsetof(FuncState, pc) == 0x30 && offsetof(FuncState, upvalues) == 0x50);

// Accessors as the macros in lstate.h / lobject.h.
inline global_State* G(lua_State* L) { return L->l_G; }
inline TObject* gt(lua_State* L) { return &L->_gt; }
inline TObject* registry(lua_State* L) { return &G(L)->_registry; }
inline TObject* defaultmeta(lua_State* L) { return &G(L)->_defaultmeta; }

// luaO_nilobject (the address luaH_get returns for a missing key).
const TObject* nilobject();
const char* type_name(int type);

}  // namespace lua50
