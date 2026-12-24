#include "game/lua/script/game_object_wrapper.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#pragma once
// The game's Lua script-variable classes (the C++ side of the scripting
// layer, above the Lua 5.0.2 library in lua50.hpp). Every value passed
// between C++ and a script is a reference-counted LuaVar:
//
//   LuaVar : RefCountClass          vptr +0, RefCount +8
//     LuaValue<T, N>                T Value at +0x10; N is the Lua type id
//       LuaNumber   <double, 4>     vtable 0x1407ff930, 0x18 bytes
//       LuaBool     <bool, 5>       vtable 0x140855a60, 0x18 bytes
//       LuaString   <std::string,6> vtable 0x140855a98, 0x30 bytes
//       LuaTable    <vector<SmartPtr<LuaVar>>, 2>  vtable 0x140855fe8, 0x28
//       LuaMap      <map<...>, 1>   vtable 0x140855ad0, 0x20 bytes
//       LuaPointer  <void*, 3>      vtable 0x140855f58  (nil/default placeholder)
//       LuaVoidPtr  <void*, 10>     vtable 0x140855b08
//     LuaUserVar                    vtable 0x140856020, 0x28 bytes, type 9;
//       base of every script-visible object (GameObjectWrapper, PlayerWrapper,
//       TaskForceClass, LuaScriptClass, the Lua* command objects ...).
//
// The game identifies a LuaVar's class with its own type records rather than
// C++ RTTI: virtual slot 4 returns a static LuaVarTypeInfo whose Parent
// chain ends at the LuaVar root. A check such as "is this a LuaString" is
// inlined everywhere as
//     info = var->Get_Type_Info(); while (info) { if (info == &T) ok; info = info->Parent; }
// (Is_Kind_Of below). Scalar/string/array/pointer/root records are owned; other records
// live in the original image and are explicit dependencies.
//
// Script methods (the LuaMemberFunctionWrapper<T> targets registered by the
// wrapper constructors, see Native/.../LuaBindings/bindings.tsv) all have the
// signature
//     LuaTable* T::Method(LuaScriptClass* script, LuaTable* params)
// and return a table of results, or nullptr for "no result". Results are
// returned through Return_Variable / Push (below), which reproduce the
// inlined SmartPtr<LuaVar> sequence exactly: AddRef the temporary, push_back
// (AddRef again or _Emplace_reallocate), Release the temporary.
//
// Scalar, string, array and pointer families have owned tables and lifetimes. Other wrappers allocate with the
// engine allocator and still write the original vtable (use_original_vtable),
// so those virtual calls dispatch into the original tables. The virtual functions
// below are declared only to call them; none is defined in the DLL.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/render/ref_count.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"

class GameObjectClass;
class PlayerClass;
class GameObjectTypeClass;

namespace luascript {

// Static type record: {unused qword, parent}. The root (LuaVar) has none.
struct LuaVarTypeInfo {
    std::uint64_t Unused;           // +0x00 (always 0)
    const LuaVarTypeInfo* Parent;   // +0x08
};
static_assert(sizeof(LuaVarTypeInfo) == 0x10);

// Type record addresses (.data; returned by virtual slot 4 of each class).
namespace type_info {
inline constexpr std::uintptr_t kLuaVar = 0x140b09e30;          // root
inline constexpr std::uintptr_t kLuaMap = 0x140a157e0;
inline constexpr std::uintptr_t kLuaTable = 0x140a15790;
inline constexpr std::uintptr_t kLuaPointer = 0x140a15800;      // <void*, 3>
inline constexpr std::uintptr_t kLuaNumber = 0x140a157c0;
inline constexpr std::uintptr_t kLuaBool = 0x140a157b0;
inline constexpr std::uintptr_t kLuaString = 0x140a157d0;
inline constexpr std::uintptr_t kLuaFunctionInt = 0x140a15810; // <void(*)(int), 7>
inline constexpr std::uintptr_t kLuaFunctionVoid = 0x140a15820;// <void(*)(), 8>
inline constexpr std::uintptr_t kLuaVoidPtr = 0x140a157f0;      // <void*, 10>
inline constexpr std::uintptr_t kLuaUserVar = 0x140a157a0;      // also every LuaMemberFunctionWrapper<T>
inline constexpr std::uintptr_t kLuaScriptClass = 0x140a15740;  // parent kLuaUserVar
inline constexpr std::uintptr_t kGameObjectWrapper = 0x140a43b18;
inline constexpr std::uintptr_t kTaskForceClass = 0x140a441e0;
inline constexpr std::uintptr_t kPlayerWrapper = 0x140a44260;
inline constexpr std::uintptr_t kGameObjectTypeWrapper = 0x140a44270;
inline constexpr std::uintptr_t kAITargetLocationWrapper = 0x140a44280;
inline constexpr std::uintptr_t kPositionWrapper = 0x140a44290;
inline constexpr std::uintptr_t kLuaDiscreteDistributionClass = 0x140a446e0;
inline constexpr std::uintptr_t kLuaFOWRevealCommandClass = 0x140a44740;
inline constexpr std::uintptr_t kLuaFOWCellsClass = 0x140a44750;
inline constexpr std::uintptr_t kLuaSFXCommandsClassClass = 0x140a448c0;
inline constexpr std::uintptr_t kBudgetWrapper = 0x140a44970;
inline constexpr std::uintptr_t kGalacticTaskForceClass = 0x140a44a40;
inline constexpr std::uintptr_t kSpaceTaskForceClass = 0x140a44a60;
inline constexpr std::uintptr_t kLandTaskForceClass = 0x140a44a80;
inline constexpr std::uintptr_t kStoryPlotWrapper = 0x140a44ab8;
inline constexpr std::uintptr_t kStoryEventWrapper = 0x140a44b28;
inline constexpr std::uintptr_t kLuaScriptWrapper = 0x140a15918;
}  // namespace type_info

// Lua type ids (virtual slot 5).
enum LuaVarType : int {
    LUAVAR_MAP = 1,
    LUAVAR_TABLE = 2,
    LUAVAR_POINTER = 3,
    LUAVAR_NUMBER = 4,
    LUAVAR_BOOL = 5,
    LUAVAR_STRING = 6,
    LUAVAR_FUNCTION_INT = 7,
    LUAVAR_FUNCTION_VOID = 8,
    LUAVAR_USERVAR = 9,
    LUAVAR_VOID_POINTER = 10,
};

// Vtables (image addresses: pass to reimpl::use_original_vtable only).
namespace vtable {
inline constexpr std::uintptr_t kLuaNumber = 0x1407ff930;
inline constexpr std::uintptr_t kLuaBool = 0x140855a60;
inline constexpr std::uintptr_t kLuaString = 0x140855a98;
inline constexpr std::uintptr_t kLuaMap = 0x140855ad0;
inline constexpr std::uintptr_t kLuaVoidPtr = 0x140855b08;
inline constexpr std::uintptr_t kLuaPointer = 0x140855f58;
inline constexpr std::uintptr_t kLuaTable = 0x140855fe8;
inline constexpr std::uintptr_t kLuaUserVar = 0x140856020;
inline constexpr std::uintptr_t kLuaScriptClass = 0x140855b40;
inline constexpr std::uintptr_t kGameObjectWrapper = 0x14089a490;  // secondary at +0x28: 0x14089a538
inline constexpr std::uintptr_t kPlayerWrapper = 0x1408aa210;
inline constexpr std::uintptr_t kGameObjectTypeWrapper = 0x1408ab6d0;
inline constexpr std::uintptr_t kTaskForceClass = 0x1408a8d38;
}  // namespace vtable

// Slots 0-3 are RefCountClass (AddRef, Release, scalar deleting destructor,
// Destroy); RefCount is the int at +8.
class LuaVar : public RefCountClass {
public:
    // Slot 4: the class's static type record.
    virtual const LuaVarTypeInfo* Get_Type_Info() = 0;
    // Slot 5: the Lua type id (LuaVarType).
    virtual int Get_Var_Type() = 0;
};
static_assert(sizeof(LuaVar) == 0x10);

// LuaValue<T, N>: the value follows the LuaVar header.
struct LuaNumber : LuaVar {
    double Value;                   // +0x10
};
static_assert(sizeof(LuaNumber) == 0x18);
static_assert(offsetof(LuaNumber, Value) == 0x10);

struct LuaBool : LuaVar {
    bool Value;                     // +0x10
};
static_assert(sizeof(LuaBool) == 0x18);
static_assert(offsetof(LuaBool, Value) == 0x10);

struct LuaString : LuaVar {
    game_stl::String Value;         // +0x10
};
static_assert(sizeof(LuaString) == 0x30);
static_assert(offsetof(LuaString, Value) == 0x10);

// std::vector<SmartPtr<LuaVar>>: a SmartPtr is a bare LuaVar* that holds
// one reference.
struct LuaTable : LuaVar {
    game_stl::Vector<LuaVar*> Value; // +0x10 first, +0x18 last, +0x20 end
};
static_assert(sizeof(LuaTable) == 0x28);
static_assert(offsetof(LuaTable, Value) == 0x10);

// std::map<SmartPtr<LuaVar>, SmartPtr<LuaVar>, LuaHashCompare>.
struct LuaMap : LuaVar {
    void* Head;                     // +0x10 tree sentinel
    std::uint64_t Size;             // +0x18
};
static_assert(sizeof(LuaMap) == 0x20);

struct LuaPointer : LuaVar {        // LuaValue<void*, 3> and <void*, 10>
    void* Value;                    // +0x10
};
static_assert(sizeof(LuaPointer) == 0x18);

// LuaUserVar (constructor 0x140249c20(this, int, bool register_members)).
// Slots 6-18 are the user-var interface; only the ones recovered code calls
// are named here (add more as they are identified).
class LuaUserVar : public LuaVar {
public:
    void* Members_First;            // +0x10 member table storage (name -> wrapper)
    void* Members_Last;             // +0x18
    int Pool_Index;                 // +0x20 the constructor's int argument
    std::uint32_t Padding24;        // +0x24
};
static_assert(sizeof(LuaUserVar) == 0x28);
static_assert(offsetof(LuaUserVar, Pool_Index) == 0x20);

// The script that is running a method (LuaScriptClass, vtable 0x140855b40).
// Opaque here: scripts are only passed on and used for error reports.
class LuaScriptClass;

// LuaUserVar virtual slot 10 (+0x50): Function_Call, the body a Lua command
// object runs when a script calls it (LuaUserVar's own is 0x14017d070,
// return null). Same signature as every script method. Use this for calls
// through an object's own vtable (e.g. LuaGameRandom::Free_Random
// tail-jumps to its own Function_Call): the call runs whatever override the
// object's class has.
inline LuaTable* Function_Call(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    using Fn = LuaTable* (*)(LuaUserVar*, LuaScriptClass*, LuaTable*);
    return (*reinterpret_cast<Fn* const*>(self))[10](self, script, params);
}

// PositionWrapper: the script view of a position, three floats; all three at
// 1e18 mean "no position". (lua_ag declares the same layout locally.)
class PositionWrapper : public LuaUserVar {
public:
    float X;                        // +0x28
    float Y;                        // +0x2c
    float Z;                        // +0x30
};
static_assert(offsetof(PositionWrapper, X) == 0x28);
static_assert(offsetof(PositionWrapper, Z) == 0x30);

// One Event_Object_In_Range registration (0x28 bytes; the vector grows by
// one through 0x140582c70 = resize(vector, size + 1)). The four LuaVar
// pointers are SmartPtr<LuaVar> (assigned with AddRef/Release).
// Event_Object_In_Range (0x140575c50) fills them; Service_Wrapper
// (0x14057f7e0) checks them.
struct RangeEventRecord {
    LuaVar* Radius;                 // +0x00 LuaNumber (script parameter 2)
    LuaVar* Callback;               // +0x08 the Lua function (parameter 1)
    LuaVar* Type_Filter;            // +0x10 GameObjectTypeWrapper or null
    LuaVar* Player_Filter;          // +0x18 PlayerWrapper or null
    bool State;                     // +0x20 left as constructed by the resize; Service_Wrapper uses it
    std::uint8_t Padding21[7];
};
static_assert(sizeof(RangeEventRecord) == 0x28);
static_assert(offsetof(RangeEventRecord, Type_Filter) == 0x10);
static_assert(offsetof(RangeEventRecord, State) == 0x20);

// GameObjectWrapper (constructor 0x14056d4c0, 0x78 bytes): the script view
// of one game object. The constructor zeroes every field and sets
// Factory_Flag = 1.
class GameObjectWrapper : public LuaUserVar {
public:
    void* Secondary_VTable;         // +0x28 (0x14089a538, second base)
    std::uint64_t Unknown30;        // +0x30 zeroed; no use identified yet
    bool Has_Range_Events;          // +0x38 set when Event_Object_In_Range adds a record
    std::uint8_t Padding39[7];
    game_stl::Vector<RangeEventRecord> Range_Events;  // +0x40 First/Last/End
    PositionWrapper* Position;      // +0x58 cached position view (Get_Position copies Object +0x78..+0x80 into it)
    GameObjectClass* Object;        // +0x60 the wrapped object (null when it died)
    LuaScriptClass* Script;         // +0x68 the script whose wrapper cache entry holds this wrapper
    bool Factory_Flag;              // +0x70 the bool argument of the wrapper factory (meaning not identified)
    std::uint8_t Padding71[7];
};
static_assert(sizeof(GameObjectWrapper) == 0x78);
static_assert(offsetof(GameObjectWrapper, Has_Range_Events) == 0x38);
static_assert(offsetof(GameObjectWrapper, Range_Events) == 0x40);
static_assert(offsetof(GameObjectWrapper, Position) == 0x58);
static_assert(offsetof(GameObjectWrapper, Object) == 0x60);
static_assert(offsetof(GameObjectWrapper, Script) == 0x68);
static_assert(offsetof(GameObjectWrapper, Factory_Flag) == 0x70);

// The owned GameObjectWrapper pair-hash cache, historically at 0x140b39380, keyed by
// {object, script, 0}. The wrapper factory 0x1405751d0(object, script, bool
// flag) (object is treated as null when (byte +0x3a0 & 2) != 0):
//   with a script: 0x140257870(cache, &result, &key) finds or inserts; when
//     result.Inserted, a new wrapper is allocated (0x1405761a0(0x802)),
//     constructed (0x14057ac10(wrapper, object)), stored at node +0x20 and
//     wrapper->Script = script; otherwise the cached wrapper is node +0x20.
//   without a script: a new uncached wrapper.
//   Either way wrapper->Factory_Flag = flag; returns the wrapper.
// Functions that inline this sequence reproduce it with these names.
struct WrapperCacheKey {
    GameObjectClass* Object;
    LuaScriptClass* Script;
    std::uint64_t Zero;
};
struct WrapperCacheResult {
    std::uint8_t* Node;             // the map node; +0x20 holds the GameObjectWrapper*
    bool Inserted;                  // +0x08
};
static_assert(sizeof(WrapperCacheKey) == 0x18);
static_assert(offsetof(WrapperCacheResult, Inserted) == 8);
inline void* Wrapper_Cache() { return &engine::lua::Game_Object_Wrapper_Cache(); }

// PlayerWrapper (constructor 0x140600d00): the script view of a player.
class PlayerWrapper : public LuaUserVar {
public:
    PlayerClass* Player;            // +0x28 (null for an invalid player)
    std::uint64_t Unknown30;        // +0x30
};
static_assert(offsetof(PlayerWrapper, Player) == 0x28);

// GameObjectTypeWrapper (constructor 0x140604a10): the script view of an
// object type.
class GameObjectTypeWrapper : public LuaUserVar {
public:
    GameObjectTypeClass* Type;      // +0x28
    std::uint64_t Unknown30;        // +0x30
};
static_assert(offsetof(GameObjectTypeWrapper, Type) == 0x28);

// AITargetLocationWrapper (vtables 0x1408abf08 / 0x1408abfb0): the script
// view of an AI target (game_interfaces.hpp). (lua_ag declares the same
// layout locally with Target as void*.)
class AITargetLocationWrapper : public LuaUserVar {
public:
    void* Secondary_VTable;
    void* Links;
    game::AITargetLocationClass* Target;  // +0x38
    LuaScriptClass* Script;
    std::uint8_t Factory_Flag;
    std::uint8_t Padding49[7];
};
static_assert(offsetof(AITargetLocationWrapper, Target) == 0x38 && sizeof(AITargetLocationWrapper)==0x50);

// --- Reference counting (the inlined SmartPtr<LuaVar> operations) -------
// AddRef/Release are virtual slots 0/1 of the object's own vtable.
inline void Add_Ref(LuaVar* var) { var->AddRef(); }
inline void Release(LuaVar* var) { var->Release(); }

// --- Type checks ---------------------------------------------------------
// The inlined parent-chain walk. var must be non-null (the original tests
// the pointer before calling slot 4).
inline bool Is_Kind_Of(LuaVar* var, std::uintptr_t type_info_va) {
    for (const LuaVarTypeInfo* info = var->Get_Type_Info(); info != nullptr; info = info->Parent) {
        if (engine::lua::Type_Matches(info,type_info_va)) return true;
    }
    return false;
}

// --- Parameters ------------------------------------------------------------
inline std::uint64_t Param_Count(const LuaTable* params) { return params->Value.size(); }
inline LuaVar* Param(const LuaTable* params, std::uint64_t index) { return params->Value.First[index]; }

// --- Construction (operator new + original vtable; nullptr when new fails) -
// The original stores RefCount = 0, the vtable, then the value.
inline LuaNumber* New_Number(double value) {
    auto* number = static_cast<LuaNumber*>(game_stl::Game_New(sizeof(LuaNumber)));
    if (number == nullptr) return nullptr;
    number->RefCount = 0;
    engine::lua::Initialize_Number_Header(number);
    number->Value = value;
    return number;
}

inline LuaBool* New_Bool(bool value) {
    auto* boolean = static_cast<LuaBool*>(game_stl::Game_New(sizeof(LuaBool)));
    if (boolean == nullptr) return nullptr;
    boolean->RefCount = 0;
    engine::lua::Initialize_Bool_Header(boolean);
    boolean->Value = value;
    return boolean;
}

// --- Results -------------------------------------------------------------
// std::vector<SmartPtr<LuaVar>>::_Emplace_reallocate(vector, where, value)
// (0x140144900): the slow path of push_back; AddRefs the stored copy and
// returns the new element.
inline LuaVar** Emplace_Reallocate(game_stl::Vector<LuaVar*>* vector, LuaVar** where, LuaVar* const* value) {
    return static_cast<LuaVar**>(leaf::Insert_Ref_Vector_TB(vector, where, value));
}

// The inlined `table->Value.push_back(SmartPtr<LuaVar>(var))` with its
// temporary: AddRef (temporary), store + AddRef or _Emplace_reallocate,
// Release (temporary). var must be non-null.
inline void Push(LuaTable* table, LuaVar* var) {
    LuaVar* temporary = var;
    Add_Ref(temporary);
    try {
    if (table->Value.Last != table->Value.End) {
        *table->Value.Last = temporary;
        Add_Ref(temporary);
        ++table->Value.Last;
    } else {
        Emplace_Reallocate(&table->Value, table->Value.Last, &temporary);
    }
    } catch(...) {Release(temporary);throw;}
    Release(temporary);
}

// Takes a result table from the pool or allocates an empty one
// (0x14024a250; recovered in lua/script/lua_script.cpp).
LuaTable* Alloc_Lua_Table();

// LuaUserVar::Return_Variable(var) (0x140256d40): nullptr for a null var,
// else a new result table holding var. The user var itself is not used.
LuaTable* Return_Variable(LuaUserVar* self, LuaVar* var);

// --- Script error reports (variadic, printf-style; kept original) ---------
// LuaScriptClass::Script_Error (0x140248190): reports through the script's
// error handler (or only sets the error flag at +0x121 when there is none).
template <class... A>
inline void Script_Error(LuaScriptClass* script, const char* format, A... args) {
    using Fn = void (*)(LuaScriptClass*, const char*, ...);
    reimpl::original<Fn>(0x140248190)(script, format, args...);
}

// LuaScriptClass::Script_Message (0x140248620): the same for warnings and
// debug output (prefixed with the thread name).
template <class... A>
inline void Script_Message(LuaScriptClass* script, const char* format, A... args) {
    using Fn = void (*)(LuaScriptClass*, const char*, ...);
    reimpl::original<Fn>(0x140248620)(script, format, args...);
}

}  // namespace luascript
