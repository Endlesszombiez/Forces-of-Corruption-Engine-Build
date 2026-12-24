#include "game/leaf/leaf_ad/leaf_api_ad.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/datapack/dp_b/gui_data_pack.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/leaf/leaf_a/slot_flags.hpp"
#include "game/behaviors/simple_e/energy_pool_behavior.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/statics/allocation.hpp"
#include "game/modes/fogged_models.hpp"
#include "game/foundation/name_references.hpp"
#include "game/leaf/leaf_il/leaf_api_il.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/config/game_constants.hpp"
#include <stdexcept>
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/draw_primitive.hpp"
#include "game/render/draw_queue.hpp"
#include "game/render/shader_quality.hpp"
#include "game/audio/miles_samples.hpp"
#include "game/render/color_components.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/string_case.hpp"
#include "game/render/terrain_rendering.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/net/callbacks.hpp"
#include "game/timing/clock.hpp"
#include "game/net/packet_chain.hpp"
// Recovered leaf group SZ. Local layout names are descriptive; original names unknown.
#include "game/players/registry_access.hpp"
#include "leaf_api_sz.hpp"
#include <Windows.h>
#include <mmsystem.h>
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <immintrin.h>
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/core/debug.hpp"
#include "game/anim/skeleton_orientation.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_qm/leaf_api_qm.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_sp/leaf_api_sp.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_sm/leaf_api_sm.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
namespace {
// timeGetTime through the game's import slot (0x1407fd900).
std::uint32_t Time_Get_Time_SZ() { return engine::timing::Clock_Ticks(); }
using U64=std::uint64_t;
using I32=std::int32_t;
using U32=std::uint32_t;
using U8=std::uint8_t;
// All virtual signatures below are fixed by their annotated call sites.
template<class Fn> Fn Slot_SZ(void* object,std::size_t index) { return (*static_cast<Fn**>(object))[index]; }
U64 Growth_SZ(U64 capacity,U64 count,U64 maximum) { return capacity>maximum-capacity/2 ? maximum : (std::max)(capacity+capacity/2,count); }
I32 Truncate_SZ(float value) { return _mm_cvttss_si32(_mm_set_ss(value)); }
U32 Color_SZ(const float* rgba) { return ((static_cast<U32>(Truncate_SZ(rgba[3]*255.0f))&255)<<24)|((static_cast<U32>(Truncate_SZ(rgba[0]*255.0f))&255)<<16)|((static_cast<U32>(Truncate_SZ(rgba[1]*255.0f))&255)<<8)|(static_cast<U32>(Truncate_SZ(rgba[2]*255.0f))&255); }
struct Vec3_SZ { U32 X,Y,Z; };
static_assert(sizeof(Vec3_SZ)==12);
struct UV_SZ { float U,V; };
static_assert(sizeof(UV_SZ)==8);
struct Vertex_SZ { Vec3_SZ Position; U32 Color; UV_SZ UV; };
static_assert(sizeof(Vertex_SZ)==24);
static_assert(offsetof(Vertex_SZ,Position)==0);
static_assert(offsetof(Vertex_SZ,Color)==12);
static_assert(offsetof(Vertex_SZ,UV)==16);
struct Record24_SZ { U64 First,Second; U8 Flag; U8 Pad[7]; };
static_assert(sizeof(Record24_SZ)==24);
static_assert(offsetof(Record24_SZ,First)==0);
static_assert(offsetof(Record24_SZ,Second)==8);
static_assert(offsetof(Record24_SZ,Flag)==16);
struct Record48_SZ { U32 Words[12]; };
static_assert(sizeof(Record48_SZ)==48);
struct Record44_SZ { U32 Words[11]; };
static_assert(sizeof(Record44_SZ)==44);
struct Owned40_SZ { U64 First,Second; U64 Reference[2]; U64 Last; };
static_assert(sizeof(Owned40_SZ)==40);
static_assert(offsetof(Owned40_SZ,First)==0);
static_assert(offsetof(Owned40_SZ,Second)==8);
static_assert(offsetof(Owned40_SZ,Reference)==16);
static_assert(offsetof(Owned40_SZ,Last)==32);
// Fields established by this group's disassembly.
struct NameType_SZ {
    U8 Pad_0[0xd9];
    U8 ShowColor;
    U8 Pad_da[0x1e];
    game_stl::String Name;
    U8 Pad_118[0x3a0];
    float Cost;
};
static_assert(offsetof(NameType_SZ,ShowColor)==0xd9);
static_assert(offsetof(NameType_SZ,Name)==0xf8);
static_assert(offsetof(NameType_SZ,Cost)==0x4b8);
// Fields established by this group's disassembly.
struct Object_SZ {
    U8 Pad_0[0x50];
    I32 Id;
    U8 Pad_54[0x4];
    I32 OwnerIndex;
    U8 Pad_5c[0x1c];
    float Position[3];
    U8 Pad_84[0x34];
    void* RouteData;
    U8 Pad_c0[0x10];
    void* Lists;
    U8 Pad_d8[0xd8];
    void* Status;
    U8 Pad_1b8[0xe0];
    NameType_SZ* Type;
    void* Model;
    U8 Pad_2a8[0x8f];
    U8 TransportFlag;
    U8 Pad_338[0x9];
    U8 BudgetFlag;
    U8 Pad_342[0x5e];
    U8 Flags;
};
static_assert(offsetof(Object_SZ,Id)==0x50);
static_assert(offsetof(Object_SZ,OwnerIndex)==0x58);
static_assert(offsetof(Object_SZ,Position)==0x78);
static_assert(offsetof(Object_SZ,RouteData)==0xb8);
static_assert(offsetof(Object_SZ,Lists)==0xd0);
static_assert(offsetof(Object_SZ,Status)==0x1b0);
static_assert(offsetof(Object_SZ,Type)==0x298);
static_assert(offsetof(Object_SZ,Model)==0x2a0);
static_assert(offsetof(Object_SZ,TransportFlag)==0x337);
static_assert(offsetof(Object_SZ,BudgetFlag)==0x341);
static_assert(offsetof(Object_SZ,Flags)==0x3a0);
// Fields established by this group's disassembly.
struct PlayerType_SZ {
    game_stl::String Name;
    U8 Pad_20[0xe8];
    U8 Neutral;
    U8 Pad_109[0x1f97];
    I32 NameCount;
};
static_assert(offsetof(PlayerType_SZ,Name)==0x0);
static_assert(offsetof(PlayerType_SZ,Neutral)==0x108);
static_assert(offsetof(PlayerType_SZ,NameCount)==0x20a0);
// Fields established by this group's disassembly.
struct Player_SZ {
    U8 Pad_0[0x28];
    game_stl::WString DisplayName;
    U8 Pad_48[0x4];
    I32 Id;
    U8 Pad_50[0x4];
    I32 Team;
    U8 Pad_58[0x10];
    PlayerType_SZ* Type;
    U8 Pad_70[0x344];
    U32 LastNameEvent;
};
static_assert(offsetof(Player_SZ,DisplayName)==0x28);
static_assert(offsetof(Player_SZ,Id)==0x4c);
static_assert(offsetof(Player_SZ,Team)==0x54);
static_assert(offsetof(Player_SZ,Type)==0x68);
static_assert(offsetof(Player_SZ,LastNameEvent)==0x3b4);
// Fields established by this group's disassembly.
struct TreeNode_SZ {
    TreeNode_SZ* Left;
    TreeNode_SZ* Parent;
    TreeNode_SZ* Right;
    U8 Color;
    U8 IsNil;
    U8 Pad_1a[0x6];
    U32 Key;
    U8 Pad_24[0x4];
    void* Value;
};
static_assert(offsetof(TreeNode_SZ,Left)==0x0);
static_assert(offsetof(TreeNode_SZ,Parent)==0x8);
static_assert(offsetof(TreeNode_SZ,Right)==0x10);
static_assert(offsetof(TreeNode_SZ,Color)==0x18);
static_assert(offsetof(TreeNode_SZ,IsNil)==0x19);
static_assert(offsetof(TreeNode_SZ,Key)==0x20);
static_assert(offsetof(TreeNode_SZ,Value)==0x28);
// Fields established by this group's disassembly.
struct StringTreeNode_SZ {
    TreeNode_SZ* Left;
    TreeNode_SZ* Parent;
    TreeNode_SZ* Right;
    U8 Color;
    U8 IsNil;
    U8 Pad_1a[0x6];
    U32 Key;
    U8 Pad_24[0x4];
    game_stl::String Value;
};
static_assert(offsetof(StringTreeNode_SZ,Left)==0x0);
static_assert(offsetof(StringTreeNode_SZ,Parent)==0x8);
static_assert(offsetof(StringTreeNode_SZ,Right)==0x10);
static_assert(offsetof(StringTreeNode_SZ,Color)==0x18);
static_assert(offsetof(StringTreeNode_SZ,IsNil)==0x19);
static_assert(offsetof(StringTreeNode_SZ,Key)==0x20);
static_assert(offsetof(StringTreeNode_SZ,Value)==0x28);
static_assert(sizeof(StringTreeNode_SZ)==0x48);
// Fields established by this group's disassembly.
struct Tree_SZ {
    TreeNode_SZ* Head;
    U64 Size;
};
static_assert(offsetof(Tree_SZ,Head)==0x0);
static_assert(offsetof(Tree_SZ,Size)==0x8);
// Fields established by this group's disassembly.
struct NameNode_SZ {
    NameNode_SZ* Next;
    NameNode_SZ* Prev;
    game_stl::String Name;
    void* Value;
};
static_assert(offsetof(NameNode_SZ,Next)==0x0);
static_assert(offsetof(NameNode_SZ,Prev)==0x8);
static_assert(offsetof(NameNode_SZ,Name)==0x10);
static_assert(offsetof(NameNode_SZ,Value)==0x30);
// Fields established by this group's disassembly.
struct DebugValue_SZ {
    U8 Pad_0[0x10];
    I32 Value;
};
static_assert(offsetof(DebugValue_SZ,Value)==0x10);
// Fields established by this group's disassembly.
struct NameListOwner_SZ {
    U8 Pad_0[0x10];
    NameNode_SZ* Head;
};
static_assert(offsetof(NameListOwner_SZ,Head)==0x10);
// Fields established by this group's disassembly.
struct LockedValue_SZ {
    game_stl::String Name;
    I32 Id;
};
static_assert(offsetof(LockedValue_SZ,Name)==0x0);
static_assert(offsetof(LockedValue_SZ,Id)==0x20);
// Fields established by this group's disassembly.
struct LockedNode_SZ {
    LockedNode_SZ* Next;
    LockedNode_SZ* Prev;
    LockedValue_SZ* Value;
};
static_assert(offsetof(LockedNode_SZ,Next)==0x0);
static_assert(offsetof(LockedNode_SZ,Prev)==0x8);
static_assert(offsetof(LockedNode_SZ,Value)==0x10);
// Fields established by this group's disassembly.
struct Mutex_SZ {
    HANDLE Handle;
    const char* Owner;
};
static_assert(offsetof(Mutex_SZ,Handle)==0x0);
static_assert(offsetof(Mutex_SZ,Owner)==0x8);
// Fields established by this group's disassembly.
struct LockedList_SZ {
    LockedNode_SZ* Head;
    U64 Size;
    U8 Pad_10[0x18];
    Mutex_SZ Mutex;
};
static_assert(offsetof(LockedList_SZ,Head)==0x0);
static_assert(offsetof(LockedList_SZ,Size)==0x8);
static_assert(offsetof(LockedList_SZ,Mutex)==0x28);
// Fields established by this group's disassembly.
struct NetworkOwner_SZ {
    U8 Pad_0[0x8];
    void* Peer;
    net::PacketQueue First;
    net::PacketQueue Second;
    net::PacketQueue Third;
    U32 Interval;
    U32 Setting;
    U64 Timeout;
    U64 Zero50;
    U64 Zero58;
    U32 Created;
    U8 Pad_64[0x4];
    U64 Zero68;
    U32 Zero70;
    U8 Pad_74[0x4];
    void* VectorVTable;
    U64 VectorData;
    U64 VectorCounts;
    CRITICAL_SECTION FirstLock;
    CRITICAL_SECTION SecondLock;
    CRITICAL_SECTION ThirdLock;
    void* Callback;
    void* Context;
    U8 Flag;
    U8 Stopped;
};
static_assert(offsetof(NetworkOwner_SZ,Peer)==0x8);
static_assert(offsetof(NetworkOwner_SZ,First)==0x10);
static_assert(offsetof(NetworkOwner_SZ,Second)==0x20);
static_assert(offsetof(NetworkOwner_SZ,Third)==0x30);
static_assert(offsetof(NetworkOwner_SZ,Interval)==0x40);
static_assert(offsetof(NetworkOwner_SZ,Setting)==0x44);
static_assert(offsetof(NetworkOwner_SZ,Timeout)==0x48);
static_assert(offsetof(NetworkOwner_SZ,Zero50)==0x50);
static_assert(offsetof(NetworkOwner_SZ,Zero58)==0x58);
static_assert(offsetof(NetworkOwner_SZ,Created)==0x60);
static_assert(offsetof(NetworkOwner_SZ,Zero68)==0x68);
static_assert(offsetof(NetworkOwner_SZ,Zero70)==0x70);
static_assert(offsetof(NetworkOwner_SZ,VectorVTable)==0x78);
static_assert(offsetof(NetworkOwner_SZ,VectorData)==0x80);
static_assert(offsetof(NetworkOwner_SZ,VectorCounts)==0x88);
static_assert(offsetof(NetworkOwner_SZ,FirstLock)==0x90);
static_assert(offsetof(NetworkOwner_SZ,SecondLock)==0xb8);
static_assert(offsetof(NetworkOwner_SZ,ThirdLock)==0xe0);
static_assert(offsetof(NetworkOwner_SZ,Callback)==0x108);
static_assert(offsetof(NetworkOwner_SZ,Context)==0x110);
static_assert(offsetof(NetworkOwner_SZ,Flag)==0x118);
static_assert(offsetof(NetworkOwner_SZ,Stopped)==0x119);
// Fields established by this group's disassembly.
struct CopyOwner_SZ {
    U64 First[3];
    game_stl::Vector<U8> Named;
    game_stl::Vector<U8> Pairs;
    U32 Values[3];
};
static_assert(offsetof(CopyOwner_SZ,First)==0x0);
static_assert(offsetof(CopyOwner_SZ,Named)==0x18);
static_assert(offsetof(CopyOwner_SZ,Pairs)==0x30);
static_assert(offsetof(CopyOwner_SZ,Values)==0x48);
// Fields established by this group's disassembly.
struct EffectSource_SZ {
    U8 Pad_0[0xa8];
    float Diffuse[4];
};
static_assert(offsetof(EffectSource_SZ,Diffuse)==0xa8);
// Fields established by this group's disassembly.
struct EffectOwner_SZ {
    U8 Pad_0[0x8];
    EffectSource_SZ* Source;
    U8 Pad_10[0xf0];
    void* Effect;
    U8 Pad_108[0x18];
    game_stl::Vector<void*> Drawables;
};
static_assert(offsetof(EffectOwner_SZ,Source)==0x8);
static_assert(offsetof(EffectOwner_SZ,Effect)==0x100);
static_assert(offsetof(EffectOwner_SZ,Drawables)==0x120);
// Fields established by this group's disassembly.
struct Texture_SZ {
    U8 Pad_0[0x10];
    void* Texture;
};
static_assert(offsetof(Texture_SZ,Texture)==0x10);
// Fields established by this group's disassembly.
struct Polyline_SZ {
    U8 Pad_0[0xe0];
    U32 Matrix[12];
    float Color[4];
    Texture_SZ* Texture;
    U32 Mode;
    U8 Pad_12c[0x4];
    game_stl::Vector<Vec3_SZ> Vertices;
};
static_assert(offsetof(Polyline_SZ,Matrix)==0xe0);
static_assert(offsetof(Polyline_SZ,Color)==0x110);
static_assert(offsetof(Polyline_SZ,Texture)==0x120);
static_assert(offsetof(Polyline_SZ,Mode)==0x128);
static_assert(offsetof(Polyline_SZ,Vertices)==0x130);
#pragma pack(push,1)
// Fields established by this group's disassembly.
struct ExtraQuad_SZ {
    U8 Pad_0[0x20];
    U32 Color;
    U8 Pad_24[0x4];
    Vec3_SZ Vertices[6];
    U8 Tail[0x4];
};
#pragma pack(pop)
static_assert(offsetof(ExtraQuad_SZ,Color)==0x20);
static_assert(offsetof(ExtraQuad_SZ,Vertices)==0x28);
static_assert(sizeof(ExtraQuad_SZ)==0x74);
// Fields established by this group's disassembly.
struct RenderOwner_SZ {
    U8 Pad_0[0xe4];
    float Matrix[12];
    U8 Pad_114[0x10];
    float Color[4];
    U8 Pad_134[0x4];
    Texture_SZ* ExtraTexture;
    Texture_SZ* Texture;
    U8 Pad_148[0x800];
    UV_SZ Offset;
    game_stl::Vector<ExtraQuad_SZ> Extras;
    U8 Pad_968[0x10];
    Vec3_SZ* Positions;
    UV_SZ* UVs;
    I32 QuadCount;
    U32 Mode;
};
static_assert(offsetof(RenderOwner_SZ,Matrix)==0xe4);
static_assert(offsetof(RenderOwner_SZ,Color)==0x124);
static_assert(offsetof(RenderOwner_SZ,ExtraTexture)==0x138);
static_assert(offsetof(RenderOwner_SZ,Texture)==0x140);
static_assert(offsetof(RenderOwner_SZ,Offset)==0x948);
static_assert(offsetof(RenderOwner_SZ,Extras)==0x950);
static_assert(offsetof(RenderOwner_SZ,Positions)==0x978);
static_assert(offsetof(RenderOwner_SZ,UVs)==0x980);
static_assert(offsetof(RenderOwner_SZ,QuadCount)==0x988);
static_assert(offsetof(RenderOwner_SZ,Mode)==0x98c);
// Fields established by this group's disassembly.
struct BatchObject_SZ {
    void* VTable;
    U8 Pad_8[0x10];
    U32 Effect;
};
static_assert(offsetof(BatchObject_SZ,VTable)==0x0);
static_assert(offsetof(BatchObject_SZ,Effect)==0x18);
// Fields established by this group's disassembly.
struct BatchManager_SZ {
    BatchObject_SZ** Items;
    I32 Count;
};
static_assert(offsetof(BatchManager_SZ,Items)==0x0);
static_assert(offsetof(BatchManager_SZ,Count)==0x8);
// Fields established by this group's disassembly.
struct Route_SZ {
    U8 Pad_0[0x30];
    void* FirstType;
    U8 Pad_38[0x8];
    void* SecondType;
    U8 Pad_48[0x4];
    float Modifier;
};
static_assert(offsetof(Route_SZ,FirstType)==0x30);
static_assert(offsetof(Route_SZ,SecondType)==0x40);
static_assert(offsetof(Route_SZ,Modifier)==0x4c);
// Fields established by this group's disassembly.
struct RouteEntry_SZ {
    U8 Pad_0[0x8];
    Route_SZ* Route;
    U8 Pad_10[0x8];
    Object_SZ* Other;
};
static_assert(offsetof(RouteEntry_SZ,Route)==0x8);
static_assert(offsetof(RouteEntry_SZ,Other)==0x18);
static_assert(sizeof(RouteEntry_SZ)==0x20);
// Fields established by this group's disassembly.
struct RouteData_SZ {
    U8 Pad_0[0x58];
    RouteEntry_SZ* Entries;
    I32 Count;
    U8 Pad_64[0x8];
    I32 Player;
};
static_assert(offsetof(RouteData_SZ,Entries)==0x58);
static_assert(offsetof(RouteData_SZ,Count)==0x60);
static_assert(offsetof(RouteData_SZ,Player)==0x6c);
// Fields established by this group's disassembly.
struct ModifierNode_SZ {
    ModifierNode_SZ* Next;
    ModifierNode_SZ* Prev;
    float Value;
    I32 Expiry;
    U32 Hash;
    U8 Pad_1c[0x4];
    leaf_h::RecordKey Key;
};
static_assert(offsetof(ModifierNode_SZ,Next)==0x0);
static_assert(offsetof(ModifierNode_SZ,Prev)==0x8);
static_assert(offsetof(ModifierNode_SZ,Value)==0x10);
static_assert(offsetof(ModifierNode_SZ,Expiry)==0x14);
static_assert(offsetof(ModifierNode_SZ,Hash)==0x18);
static_assert(offsetof(ModifierNode_SZ,Key)==0x20);
static_assert(sizeof(ModifierNode_SZ)==0x40);
// Fields established by this group's disassembly.
struct ModifierList_SZ {
    ModifierNode_SZ* Head;
    U64 Size;
};
static_assert(offsetof(ModifierList_SZ,Head)==0x0);
static_assert(offsetof(ModifierList_SZ,Size)==0x8);
// Fields established by this group's disassembly.
struct TransportVector_SZ {
    U8 Pad_0[0x8];
    Object_SZ** Data;
    I32 Count;
};
static_assert(offsetof(TransportVector_SZ,Data)==0x8);
static_assert(offsetof(TransportVector_SZ,Count)==0x10);
// Fields established by this group's disassembly.
struct ProjectionManager_SZ {
    U8 Pad_0[0x90];
    void* Camera;
};
static_assert(offsetof(ProjectionManager_SZ,Camera)==0x90);
// Fields established by this group's disassembly.
struct ViewOwner_SZ {
    U8 Pad_0[0xfc0];
    void* Camera;
    U8 Pad_fc8[0x40];
    float Width;
    float Height;
    U8 Pad_1010[0x10a8];
    Object_SZ* Target;
    U8 Pad_20c0[0x5c];
    U32 Mode;
};
static_assert(offsetof(ViewOwner_SZ,Camera)==0xfc0);
static_assert(offsetof(ViewOwner_SZ,Width)==0x1008);
static_assert(offsetof(ViewOwner_SZ,Height)==0x100c);
static_assert(offsetof(ViewOwner_SZ,Target)==0x20b8);
static_assert(offsetof(ViewOwner_SZ,Mode)==0x211c);
// Fields established by this group's disassembly.
struct Task_SZ {
    U8 Pad_0[0x8];
    NameType_SZ* Type;
    float Value;
    U32 Timer[2];
    float Current;
    I32 Id;
};
static_assert(offsetof(Task_SZ,Type)==0x8);
static_assert(offsetof(Task_SZ,Value)==0x10);
static_assert(offsetof(Task_SZ,Timer)==0x14);
static_assert(offsetof(Task_SZ,Current)==0x1c);
static_assert(offsetof(Task_SZ,Id)==0x20);
// Dynamic vector entries are 24 bytes; the array starts eight bytes after Lists.
struct TaskList_SZ { void* VTable; Task_SZ** Data; I32 Count; U32 CapacityFlags; };
static_assert(sizeof(TaskList_SZ)==24);
static_assert(offsetof(TaskList_SZ,VTable)==0);
static_assert(offsetof(TaskList_SZ,Data)==8);
static_assert(offsetof(TaskList_SZ,Count)==16);
static_assert(offsetof(TaskList_SZ,CapacityFlags)==20);
struct TaskArray_SZ { U64 Header; TaskList_SZ Lists[1]; };
static_assert(offsetof(TaskArray_SZ,Header)==0);
static_assert(offsetof(TaskArray_SZ,Lists)==8);
// Fields established by this group's disassembly.
struct ReleaseRecord_SZ {
    void* Reference;
    void* VTable;
    void* Data;
    I32 Count;
    U32 CapacityFlags;
    U32 Id;
    U8 Pad_24[0x4];
    NameType_SZ* Type;
    I32 Index;
    U8 Flag;
    U8 Tail[0x3];
};
static_assert(offsetof(ReleaseRecord_SZ,Reference)==0x0);
static_assert(offsetof(ReleaseRecord_SZ,VTable)==0x8);
static_assert(offsetof(ReleaseRecord_SZ,Data)==0x10);
static_assert(offsetof(ReleaseRecord_SZ,Count)==0x18);
static_assert(offsetof(ReleaseRecord_SZ,CapacityFlags)==0x1c);
static_assert(offsetof(ReleaseRecord_SZ,Id)==0x20);
static_assert(offsetof(ReleaseRecord_SZ,Type)==0x28);
static_assert(offsetof(ReleaseRecord_SZ,Index)==0x30);
static_assert(offsetof(ReleaseRecord_SZ,Flag)==0x34);
static_assert(sizeof(ReleaseRecord_SZ)==0x38);
// Fields established by this group's disassembly.
struct ReleaseOwner_SZ {
    TreeNode_SZ* Head;
    U64 Size;
    void* Manager;
    U64 Enabled;
};
static_assert(offsetof(ReleaseOwner_SZ,Head)==0x0);
static_assert(offsetof(ReleaseOwner_SZ,Size)==0x8);
static_assert(offsetof(ReleaseOwner_SZ,Manager)==0x10);
static_assert(offsetof(ReleaseOwner_SZ,Enabled)==0x18);
#pragma pack(push,1)
// Fields established by this group's disassembly.
struct Connection_SZ {
    void* Handle;
    std::uint16_t Flags;
    U8 Flag;
    U8 Pad_b[0x1];
    U64 Zeros[6];
    U8 State;
    U8 Pad_3d[0x3];
    U32 Count;
    U8 Pad_44[0x4];
    U64 Key;
};
#pragma pack(pop)
static_assert(offsetof(Connection_SZ,Handle)==0x0);
static_assert(offsetof(Connection_SZ,Flags)==0x8);
static_assert(offsetof(Connection_SZ,Flag)==0xa);
static_assert(offsetof(Connection_SZ,Zeros)==0xc);
static_assert(offsetof(Connection_SZ,State)==0x3c);
static_assert(offsetof(Connection_SZ,Count)==0x40);
static_assert(offsetof(Connection_SZ,Key)==0x48);
static_assert(sizeof(Connection_SZ)==0x50);
// Fields established by this group's disassembly.
struct ConnectionOwner_SZ {
    U8 Pad_0[0x20];
    Connection_SZ Connections[32];
    U8 Counts[16];
    NameNode_SZ* Head;
};
static_assert(offsetof(ConnectionOwner_SZ,Connections)==0x20);
static_assert(offsetof(ConnectionOwner_SZ,Counts)==0xa20);
static_assert(offsetof(ConnectionOwner_SZ,Head)==0xa30);

void Lock_SZ(Mutex_SZ* mutex,const char* format) {
    if(WaitForSingleObject(mutex->Handle,10000)==0) mutex->Owner=nullptr;
    else Debug_Printf(format,mutex->Owner ? mutex->Owner : "Unknown");
}
void Unlock_SZ(Mutex_SZ* mutex) {
    const char* owner=mutex->Owner; mutex->Owner=nullptr;
    if(!ReleaseMutex(mutex->Handle)) Debug_Printf("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\012",GetLastError(),"RunDebugBuild",owner);
}
TreeNode_SZ* Next_SZ(TreeNode_SZ* node) {
    if(!node->Right->IsNil) { node=node->Right; while(!node->Left->IsNil) node=node->Left; }
    else { auto* parent=node->Parent; while(!parent->IsNil && node==parent->Right) { node=parent; parent=parent->Parent; } node=parent; }
    return node;
}
void Release_Buffer_SZ(ReleaseRecord_SZ* record) {
    if(record->Data) {
        if(record->CapacityFlags&0x80000000U) HeapFree(GetProcessHeap(),0,record->Data);
        else game_stl::Game_Delete(record->Data,0);
        record->CapacityFlags&=0x80000000U; record->Data=nullptr; record->Count=0;
    }
}
} // namespace
namespace leaf {

void* Copy_Composite_Vectors_SZ(void* self,const void* source) {
    auto* out=static_cast<CopyOwner_SZ*>(self); auto* in=static_cast<const CopyOwner_SZ*>(source);
    out->First[0]=in->First[0]; out->First[1]=in->First[1]; out->First[2]=in->First[2];
    // Both helpers ignore R9, which the original loads from an uninitialized home byte.
    if(&out->Named!=&in->Named) Assign_Named40_Vector_SP(&out->Named,in->Named.First,in->Named.Last);
    if(&out->Pairs!=&in->Pairs) Assign_Pairs8_SL(&out->Pairs,in->Pairs.First,in->Pairs.Last);
    out->Values[0]=in->Values[0]; out->Values[1]=in->Values[1]; out->Values[2]=in->Values[2]; return self;
}
REIMPL_REPLACE(0x1405a68b0,leaf::Copy_Composite_Vectors_SZ);
void Log_Named_Values_SZ(void* self) {
    auto* owner=static_cast<NameListOwner_SZ*>(self);
    for(auto* node=owner->Head->Next;node!=owner->Head;node=node->Next)
        Debug_Printf("\011Key = %s; RefCount = %d\012",node->Name.c_str(),static_cast<DebugValue_SZ*>(node->Value)->Value);
}
REIMPL_REPLACE(0x14022b160,leaf::Log_Named_Values_SZ);

bool Check_Target_Budget_SZ(void* /*unused*/,void* object,void* target,std::uint8_t flag) {
    if(!(static_cast<NameType_SZ*>(target)->Cost>0.0f)) return true;
    auto* source=static_cast<Object_SZ*>(object);
    if(source->BudgetFlag==255) {
        Debug_Printf("WARNING - Object '%s' requires energy to shoot, but it doesn't have the POWERED behavior!\012",source->Type->Name.c_str()); return false;
    }
    // signature from call site 14054adb6: RCX=object, EDX=15; RAX becomes receiver.
    void* budget=Slot_SZ<void*(*)(void*,U32)>(object,2)(object,15);
    return behaviors::Check_Projectile_Energy(reinterpret_cast<std::uintptr_t>(budget),object,target,flag);
}
REIMPL_REPLACE(0x14054ad30,leaf::Check_Target_Budget_SZ);
bool Reset_First_Task_SZ(void* unused,void* object,std::int32_t index) {
    (void)unused;
    auto* owner=static_cast<Object_SZ*>(object); auto* lists=static_cast<TaskArray_SZ*>(owner->Lists);
    if(!lists || lists->Lists[index].Count<=0) return false;
    auto* task=lists->Lists[index].Data[0]; const float value=task->Value;
    Set_Registry_Value_And_Scaled(task->Timer,value); task->Current=value;
    Debug_Printf("Frame %d: Planet %s: Production queue - Queued production_location_object '%s' now under production by player %d: countdown is now %.2f seconds.\012",*engine::simulation::Synchronizer_Field<I32,0x0>(),owner->Type->Name.c_str(),task->Type->Name.c_str(),task->Id,static_cast<double>(task->Value));
    return true;
}
REIMPL_REPLACE(0x1404033c0,leaf::Reset_First_Task_SZ);
// Native implementation in game/io/archive_manager.cpp.
void* Find_Locked_Id_SZ(void* self,std::int32_t id) {
    auto* owner=static_cast<LockedList_SZ*>(self); if(!owner->Size) return nullptr;
    Lock_SZ(&owner->Mutex,reimpl::at<const char>(0x140851c50));
    LockedValue_SZ* found=nullptr;
    for(auto* node=owner->Head->Next;node!=owner->Head;node=node->Next) if(node->Value && node->Value->Id==id) { found=node->Value; break; }
    Unlock_SZ(&owner->Mutex); return found;
}
REIMPL_REPLACE(0x14021b210,leaf::Find_Locked_Id_SZ);

void* Find_Or_Insert_String_SZ(void* self,const std::uint32_t* key) {
    auto* tree=static_cast<Tree_SZ*>(self); auto* head=tree->Head; auto* current=head->Parent; auto* best=head;
    struct Location { TreeNode_SZ* Parent; U32 Left; U32 Pad; } location{current,0,0};
    while(!current->IsNil) {
        location.Parent=current;
        if(current->Key<*key) { current=current->Right; location.Left=0; }
        else { best=current; current=current->Left; location.Left=1; }
    }
    if(best->IsNil || *key<best->Key) {
        if(tree->Size==0x38e38e38e38e38eULL) throw std::length_error("Type tag tree too long");
        auto* node=static_cast<StringTreeNode_SZ*>(game_stl::Game_New(0x48));
        node->Key=*key; const U64 zero=0; std::memcpy(node->Value.Buffer,&zero,8); node->Value.Size=0; node->Value.Capacity=15;
        node->Left=head; node->Parent=head; node->Right=head; node->Color=0; node->IsNil=0;
        best=static_cast<TreeNode_SZ*>(Insert_Tree_Node_QI(tree,&location,node));
    }
    return &reinterpret_cast<StringTreeNode_SZ*>(best)->Value;
}
REIMPL_REPLACE(0x14036ff30,leaf::Find_Or_Insert_String_SZ);
void Resize_Zero_Records44_SZ(void* self,std::uint64_t count) {
    auto* vector=static_cast<game_stl::Vector<Record44_SZ>*>(self); const U64 size=vector->size();
    if(count<size) vector->Last=vector->First+count;
    else if(count>size) {
        // 14015d120 does not read the uninitialized R8 stack pointer.
        if(count>vector->capacity()) { Grow_Zero_Records44_SN(self,count); return; }
        const auto bytes=(count-size)*44; std::memset(vector->Last,0,static_cast<std::size_t>(bytes)); vector->Last+=count-size;
    }
}
REIMPL_REPLACE(0x14015d780,leaf::Resize_Zero_Records44_SZ);
void* Grow_Matrices_SZ(void* self,std::uint64_t count) {
    auto* vector=static_cast<game_stl::Vector<Record48_SZ>*>(self);
    constexpr U64 maximum=0x555555555555555ULL;
    if(count>maximum) leaf::Throw_Container_Length_RX();
    const U64 capacity=Growth_SZ(vector->capacity(),count,maximum);
    auto* data=reimpl::original<Record48_SZ*(*)(void*,U64)>(0x140148a80)(self,capacity);
    // Funclet 1407e2e10 frees raw storage; new default-constructed records have no writes/destructor.
    try { Copy_Records48_LK(vector->First,vector->Last,data); }
    catch(...) { game_stl::Deallocate_Bytes(data,capacity*48); throw; }
    if(vector->First) game_stl::Deallocate_Bytes(vector->First,vector->capacity()*48);
    vector->First=data; vector->Last=data+count; vector->End=data+capacity; return vector->End;
}
REIMPL_REPLACE(0x140147ed0,leaf::Grow_Matrices_SZ);
void Grow_Zero_Records24_SZ(void* self,std::uint64_t count) {
    auto* vector=static_cast<game_stl::Vector<Record24_SZ>*>(self); constexpr U64 maximum=0xaaaaaaaaaaaaaaaULL;
    if(count>maximum) leaf::Throw_Container_Length_RX();
    const U64 oldSize=vector->size(), capacity=Growth_SZ(vector->capacity(),count,maximum);
    auto* data=static_cast<Record24_SZ*>(statics::Allocate<24>(self,capacity));
    // Funclet 1407e47e0 frees storage; the records are trivially destructible.
    try {
        for(U64 i=oldSize;i<count;++i) { data[i].First=0; data[i].Second=0; data[i].Flag=0; }
        for(auto* in=vector->First;in!=vector->Last;++in) std::memcpy(data+(in-vector->First),in,24);
    } catch(...) { game_stl::Deallocate_Bytes(data,capacity*24); throw; }
    reimpl::original<void(*)(void*,void*,U64,U64)>(0x1404bdda0)(self,data,count,capacity);
}
REIMPL_REPLACE(0x14053b450,leaf::Grow_Zero_Records24_SZ);
void* Insert_Record52_SZ(void* self,void* position,const void* value) {
    auto* vector=static_cast<game_stl::Vector<leaf_h::ToolTipInfo>*>(self);
    auto* where=static_cast<leaf_h::ToolTipInfo*>(position); const auto index=where-vector->First;
    constexpr U64 maximum=0x4ec4ec4ec4ec4ecULL; const U64 size=vector->size();
    if(size==maximum) leaf::Throw_Container_Length_RX();
    const U64 capacity=Growth_SZ(vector->capacity(),size+1,maximum);
    auto* data=static_cast<leaf_h::ToolTipInfo*>(statics::Allocate<52>(self,capacity)); auto* inserted=data+index;
    // Funclet 1407e4020 deallocates only: all elements are trivial 13-dword records.
    try {
        leaf_h::ToolTipInfo_Assign(inserted,static_cast<const leaf_h::ToolTipInfo*>(value));
        if(where==vector->Last) {
            auto* out=data; for(auto* in=vector->First;in!=vector->Last;++in,++out) leaf_h::ToolTipInfo_Assign(out,in);
        } else {
            auto* out=data; for(auto* in=vector->First;in!=where;++in,++out) leaf_h::ToolTipInfo_Assign(out,in);
            out=inserted+1; for(auto* in=where;in!=vector->Last;++in,++out) leaf_h::ToolTipInfo_Assign(out,in);
        }
    } catch(...) { game_stl::Deallocate_Bytes(data,capacity*52); throw; }
    if(vector->First) game_stl::Deallocate_Bytes(vector->First,vector->capacity()*52);
    vector->First=data; vector->Last=data+size+1; vector->End=data+capacity; return inserted;
}
REIMPL_REPLACE(0x14040b910,leaf::Insert_Record52_SZ);
void* Insert_Owned_Record40_SZ(void* self,void* position,const void* value) {
    auto* vector=static_cast<game_stl::Vector<Owned40_SZ>*>(self);auto* where=static_cast<Owned40_SZ*>(position);
    const auto index=vector->First?where-vector->First:0;const U64 size=vector->First?vector->size():0,maximum=0x666666666666666ULL;
    if(size==maximum)throw std::length_error("WeightedTypeList capacity");
    const U64 capacity=Growth_SZ(vector->First?vector->capacity():0,size+1,maximum);
    auto* data=static_cast<Owned40_SZ*>(game_stl::Allocate_Bytes(capacity*40));auto* inserted=data+index;
    auto* source=static_cast<const Owned40_SZ*>(value);bool ownsInserted=false,ownsPrefix=false;
    try{
        inserted->First=source->First;inserted->Second=source->Second;Copy_Registered_String_QE(inserted->Reference,source->Reference);inserted->Last=source->Last;ownsInserted=true;
        Copy_Record40_Range_QM(self,vector->First,where,data);ownsPrefix=true;
        Copy_Record40_Range_QM(self,where,vector->Last,inserted+1);
    }catch(...){
        if(ownsPrefix)for(auto* p=data;p!=inserted;++p)foundation::Destroy_Name_Reference(p->Reference);
        if(ownsInserted)foundation::Destroy_Name_Reference(inserted->Reference);
        game_stl::Deallocate_Bytes(data,capacity*40);throw;
    }
    Replace_Weighted_Record_Storage_IL(self,data,size+1,capacity);return inserted;
}
REIMPL_REPLACE(0x14068d280,leaf::Insert_Owned_Record40_SZ);

void Draw_Polyline_SZ(void* self) {
    auto* owner=static_cast<Polyline_SZ*>(self);
    if(owner->Vertices.size()<2) return;
    void* texture=owner->Texture ? owner->Texture->Texture : nullptr;
    const U32 color=Color_SZ(owner->Color); Set_Matrix_And_Enable_SQ(owner->Matrix);
    U64 raw=0; Add_Int_To_Indexed_Entry_And_Lock(static_cast<I32>(owner->Vertices.size()),&raw);
    auto* vertices=reinterpret_cast<Vertex_SZ*>(raw);
    U32 i=0;
    while(static_cast<U64>(i)<owner->Vertices.size()) {
        vertices[i].Position.X=owner->Vertices.First[i].X; vertices[i].Position.Y=owner->Vertices.First[i].Y; vertices[i].Position.Z=owner->Vertices.First[i].Z;
        vertices[i].Color=color; vertices[i].UV={0.0f,0.0f}; ++i;
    }
    Set_Slot_Object_Flags(0,texture,0,0);
    Bump_Slot_B_Then_Tail_14017fc70(3,owner->Mode,1,0);
}
REIMPL_REPLACE(0x140428ff0,leaf::Draw_Polyline_SZ);
void Draw_Colored_Quads_SZ(void* self) {
    auto* owner=static_cast<RenderOwner_SZ*>(self); const U32 color=Color_SZ(owner->Color);
    float direction[4]={0.0f,0.0f,1.0f,0.0f}; float matrix[12]; std::memcpy(matrix,owner->Matrix,48);
    align_resource_basis(matrix,direction);
    for(int i: {2,6,10}) matrix[i]=std::bit_cast<float>(std::bit_cast<U32>(matrix[i])^0x80000000U);
    Set_Matrix_And_Enable_SQ(reinterpret_cast<const U32*>(matrix));
    U64 raw=0; Add_Int_To_Indexed_Entry_And_Lock(static_cast<I32>(static_cast<U32>(owner->QuadCount)*6U),&raw);
    auto* vertices=reinterpret_cast<Vertex_SZ*>(raw);
    const auto count=static_cast<std::int64_t>(static_cast<I32>(static_cast<U32>(owner->QuadCount)*6U));
    // The original unrolls four at a time; each source is reloaded before its vertex.
    for(std::int64_t i=0;i<count;++i) {
        const float u=owner->Offset.U+owner->UVs[i].U; const float v=owner->UVs[i].V+owner->Offset.V;
        vertices[i].Position.X=owner->Positions[i].X; vertices[i].Position.Y=owner->Positions[i].Y; vertices[i].Position.Z=owner->Positions[i].Z;
        vertices[i].Color=color; vertices[i].UV={u,v};
    }
    Set_Slot_Object_Flags(0,owner->Texture ? owner->Texture->Texture : nullptr,0,0);
    Bump_Slot_B_Then_Tail_14017fc70(0,owner->Mode,0,0);
    if(owner->Extras.size()) {
        Add_Int_To_Indexed_Entry_And_Lock(static_cast<I32>(owner->Extras.size()*6),&raw); vertices=reinterpret_cast<Vertex_SZ*>(raw);
        U32 quad=0;
        while(static_cast<U64>(quad)<owner->Extras.size()) {
            for(U32 j=0;j<6;++j) {
                auto& out=vertices[static_cast<U64>(quad)*6+j]; auto& in=owner->Extras.First[quad];
                const U32 c=in.Color; out.Position.X=in.Vertices[j].X; out.Position.Y=in.Vertices[j].Y; out.Position.Z=in.Vertices[j].Z; out.Color=c;
                // Original 140a28610: two triangles, ordered with the stored extra-quad positions.
                static constexpr UV_SZ extra_uvs[]={{1.f,1.f},{1.f,0.f},{0.f,0.f},{0.f,0.f},{0.f,1.f},{1.f,1.f}};
                out.UV=extra_uvs[j];
            }
            ++quad;
        }
        Set_Slot_Object_Flags(0,owner->ExtraTexture ? owner->ExtraTexture->Texture : nullptr,0,0);
        Bump_Slot_B_Then_Tail_14017fc70(0,1,0,0);
    }
}
REIMPL_REPLACE(0x14037fa50,leaf::Draw_Colored_Quads_SZ);
void Draw_Effect_Batches_SZ(std::int32_t buffer,std::uintptr_t unused,std::uint32_t first) {
    (void)unused;
    engine::graphics::Draw_Queued_Primitive_Batches(buffer,first,engine::graphics::Shader_Quality());
}
REIMPL_REPLACE(0x14026f440,leaf::Draw_Effect_Batches_SZ);
void Update_Player_Relations_SZ(void* self) {
    auto* players=static_cast<game_stl::Vector<Player_SZ*>*>(self);
    for(I32 i=0;i<static_cast<I32>(players->size());++i) {
        auto* player=players->First[i]; if(!player) continue;
        Debug_Printf("PlayerID %d (%S %s): ",player->Id,player->DisplayName.c_str(),player->Type->Name.c_str());
        for(I32 j=0;j<static_cast<I32>(players->size());++j) {
            auto* other=players->First[j]; if(!other) continue;
            U32 relation; const char* format;
            if(reimpl::original<bool(*)(void*)>(0x140294e10)(player) || (other->Type && other->Type->Neutral)) { relation=2; format="Neutral(%d - %ls)  "; }
            else if(player==other || (player->Team!=-1 && player->Team==other->Team)) { relation=0; format="Ally(%d - %ls)  "; }
            else { relation=1; format="Enemy(%d - %ls)  "; }
            Set_Indexed_Dword_SC(player,other->Id,relation); Debug_Printf(format,other->Id,other->DisplayName.c_str());
        }
    }
}
REIMPL_REPLACE(0x140297470,leaf::Update_Player_Relations_SZ);
std::uintptr_t Draw_Material_Passes_SZ(void* self,std::uintptr_t parameter,std::uintptr_t values) {
    return engine::graphics::Render_Terrain_Stored_Color_Passes(self,reinterpret_cast<void*>(parameter),reinterpret_cast<void*>(values));
}
bool Queue_Special_Ability_SZ(void* unused,void* object,void* ability) {
    (void)unused; if(!object || !ability) return false; auto* source=static_cast<Object_SZ*>(object);
    if(source->TransportFlag==255) { if(!Sub_Query_Greater_Than_Zero_Entry(object,reinterpret_cast<std::uintptr_t>(ability))) return false; }
    else {
        auto* children=static_cast<TransportVector_SZ*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(object)))); if(!children) return false;
        Object_SZ* match=nullptr;
        for(I32 i=0;i<children->Count;++i) if(children->Data[i] && Sub_Query_Greater_Than_Zero_Entry(children->Data[i],reinterpret_cast<std::uintptr_t>(ability))) { match=children->Data[i]; break; }
        if(!match) return false;
        struct Manager { U8 Pad[0xa0]; U8 Objects[1]; }; static_assert(offsetof(Manager,Objects)==0xa0);
        if(reimpl::original<bool(*)(void*,U64,U64,U8)>(0x140326a30)((*engine::modes::Manager_Field<Manager*,0x38>())->Objects,reinterpret_cast<U64>(match),reinterpret_cast<U64>(ability),0)) return false;
    }
    void* memory=game_stl::Game_New(0x158); void* event=memory ? SpecialAbilityEvent_Construct_QE(memory) : nullptr;
    reimpl::original<void(*)(void*,void*,void*)>(0x1404b5320)(event,object,ability); Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event); return true;
}
REIMPL_REPLACE(0x1403cf3c0,leaf::Queue_Special_Ability_SZ);
void Clear_Contained_GUI_Indices_SZ(void*,void* object) {
    if (!object) return;
    foundation::OwnedTrivialVector<GameObjectClass*> members;
    Append_Contained_Objects_CF(object,members.Storage(),0);
    for (int i=0; i<members.Count(); ++i) {
        auto* unit = members[i];
        // Grid retries must preserve fixed slots, unlike leader replacement.
        if (!unit || (unit->GUIData && unit->GUIData->Bytes_30[2])) continue;
        Dispatch_GUI_Index_AD(unit,-1);
    }
}
REIMPL_REPLACE(0x1403ccbe0,leaf::Clear_Contained_GUI_Indices_SZ);
void Queue_Uppercase_Name_SZ(void* self,std::int32_t index) {
    auto* player=static_cast<Player_SZ*>(self);
    if(!player->Type || index<0 || index>=player->Type->NameCount || !*engine::modes::Manager_Field<void*,0x38>()) return;
    if(static_cast<U32>(Time_Get_Time_SZ()-engine::timing::Clock_Origin())<player->LastNameEvent+5000U) return;
    auto* text=reimpl::original<game_stl::String*(*)(void*,I32)>(0x14033e6c0)(player->Type,index); if(!text) return;
    char uppercase[256]; const char* in=text->c_str(); char* out=uppercase; do { *out=*in; ++out; } while(*in++);
    foundation::Uppercase(uppercase);
    const U32 hash=crc32_bytes_Entry(uppercase,static_cast<U32>(std::strlen(uppercase)),0);
    void* memory=game_stl::Game_New(0x30); void* event=memory ? reimpl::original<void*(*)(void*)>(0x1404d6a60)(memory) : nullptr;
    reimpl::original<void(*)(void*,U32)>(0x1404d6b90)(event,hash); Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
    player->LastNameEvent=Time_Get_Time_SZ()-engine::timing::Clock_Origin();
}
REIMPL_REPLACE(0x14027ffa0,leaf::Queue_Uppercase_Name_SZ);
void Refresh_Owner_Color_SZ(void* self) {
    auto* object=static_cast<Object_SZ*>(self); if(!object->Model) return;
    float color[4];
    if(object->Type->ShowColor && *engine::config::Game_Constants_Field<U8,0x11e0>() && static_cast<std::int8_t>(object->Flags)>=0 && !(object->Flags&64)) {
        void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->OwnerIndex);
        Float4_Set_One(color);
        const float* source;
        if(leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) source=static_cast<const float*>(Lookup_Owner_Table_Element_SE(player));
        else source=static_cast<const float*>(Select_Field_By_Current(static_cast<Player_SZ*>(player)->Type,0));
        std::memcpy(color,source,16); engine::graphics::Set_Color_Alpha(color,128);
        Set_Hierarchy_Model_Flag_OS(object->Model,1); Refresh_Occlusion_Attachments_RN(object->Model,1,color);
    } else {
        Set_Hierarchy_Model_Flag_OS(object->Model,0);
        auto* value=engine::graphics::Color_Constructor<float*(*)(float*,I32,I32,I32,I32)>(color,255,255,255,255);
        Refresh_Occlusion_Attachments_RN(object->Model,0,value);
    }

}
REIMPL_REPLACE(0x1403a9630,leaf::Refresh_Owner_Color_SZ);
void Draw_Target_Marker_SZ(void* self) {
    auto* owner=static_cast<ViewOwner_SZ*>(self); if(owner->Mode-2U>1 || !owner->Target) return;
    float position[3]; std::memcpy(position,owner->Target->Position,12); float x=0.0f,y=0.0f;
    Project_World_Point_BW((*engine::modes::Manager_Field<ProjectionManager_SZ*,0x38>())->Camera,position,&x,&y,nullptr);
    x=x*owner->Width; y=y*owner->Height;
    float color[4]={1.0f,1.0f,1.0f,0.0f}; float origin[4],direction[4];
    Camera_Pixel_Ray_RY(owner->Camera,Truncate_SZ(x),Truncate_SZ(y),origin,direction); origin[2]=0.0f;
    void* object=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x210));
    // signature from call site 1402fcf62: RCX=result, RDX=origin, R8=color; R9 is vtable scratch.
    Slot_SZ<void(*)(void*,const float*,const float*)>(object,25)(object,origin,color);
}
REIMPL_REPLACE(0x1402fce50,leaf::Draw_Target_Marker_SZ);


void Clear_Fogged_Models_SZ(void* self) {engine::modes::fog::Clear(self);}
REIMPL_REPLACE(0x1404eae10,leaf::Clear_Fogged_Models_SZ);
float Aggregate_Trade_Route_Modifiers_SZ(void* unused,void* object,void* output,std::uint8_t bypass) {
    (void)unused; auto* source=static_cast<Object_SZ*>(object); auto* data=static_cast<RouteData_SZ*>(source->RouteData);
    void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),data->Player); if(!player) return 0.0f;
    float sum=0.0f;
    for(I32 i=0;i<data->Count;++i) {
        auto entry=data->Entries[i]; auto* route=entry.Route; if(!route) continue;
        if(source->Type!=route->FirstType && source->Type!=route->SecondType) continue;
        if(entry.Other->Type!=route->FirstType && entry.Other->Type!=route->SecondType) continue;
        if(bypass!=1 && !Child_Id_Lookup_Then_Flag_Clear(entry.Other,player,0)) continue;
        if(route->Modifier>0.0f) sum=sum+route->Modifier;
    }
    float multiplier=0.0f; if(source->Type) multiplier=static_cast<float>(Int_From_Owner_Or_Object_Sub(source->Type,source));
    const float value=multiplier*sum; if(!output) return value;
    auto* list=static_cast<ModifierList_SZ*>(output); leaf_h::RecordKey key;
    leaf_h::Key_Init_From_Source(&key,reinterpret_cast<const leaf_h::RecordSource*>(source),3,0);
    if(value==0.0f) { (void)Erase_Matching_Records_JL(output,&key); Clear_Object_Key_Record(&key); return value; }
    // Immutable .rdata duration at 140891814 is -1; original branch therefore selects no expiry.
    const I32 expiry=-1; ModifierNode_SZ* match=nullptr;
    for(auto* node=list->Head->Next;node!=list->Head;node=node->Next) if(!leaf_h::Record_Key_Not_Equal(&node->Key,&key)) { match=node; break; }
    if(match) {
        match->Value=value; match->Expiry=expiry; match->Hash=crc32_bytes_Entry("TEXT_ECONOMY_TRADE_ROUTES",25,0);
    } else {
        leaf_h::RecordKey copy; Copy_Object_Key_Record_Entry(&copy,&key);
        const U32 hash=crc32_bytes_Entry("TEXT_ECONOMY_TRADE_ROUTES",25,0); auto* head=list->Head;
        if(list->Size==0x3ffffffffffffffULL) reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1408182b0));
        auto* node=static_cast<ModifierNode_SZ*>(game_stl::Game_New(64)); node->Value=value; node->Expiry=expiry; node->Hash=hash; Copy_Object_Key_Record_Entry(&node->Key,&copy);
        ++list->Size; auto* previous=head->Prev; node->Prev=previous; node->Next=head; head->Prev=node; previous->Next=node;
        Clear_Object_Key_Record(&copy);
    }
    Clear_Object_Key_Record(&key); return value;
}
REIMPL_REPLACE(0x1403f6210,leaf::Aggregate_Trade_Route_Modifiers_SZ);
} // namespace leaf
