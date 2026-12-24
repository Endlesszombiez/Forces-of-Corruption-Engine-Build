#include <vector>
#include <stdexcept>
#include "game/modes/land_pathfinder.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/leaf/leaf_gg/leaf_api_gg.hpp"
#include "game/foundation/record_vector_cleanup.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/leaf/leaf_ga/leaf_api_ga.hpp"
#include "game/statics/record104_storage.hpp"
#include "game/statics/record12_storage.hpp"
#include "game/foundation/identity_affine.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/foundation/path.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/text/raster_font.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/terrain_ribbon.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/render/model_hierarchy.hpp"
#include <bit>
#include <xmmintrin.h>
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jr/leaf_api_jr.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_mv/leaf_api_mv.hpp"
#include "game/leaf/leaf_nn/leaf_api_nn.hpp"
#include "game/leaf/leaf_pj/leaf_api_pj.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
// Recovery group pv. Original names unknown unless identified below.
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_pv/leaf_api_pv.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_cr/leaf_api_cr.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_li/leaf_api_li.hpp"
#include "game/anim/animation_bits.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/collision/collision_common.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>
namespace {
// 14050d540: graph cells (28 bytes), count-prefixed adjacency lists, and arena-backed components.
struct GraphCell { std::uint32_t Unknown0[2]; std::uint32_t Width,Height; std::int32_t Type; std::uint32_t Component; std::uint8_t Visited,Padding[3]; };
static_assert(sizeof(GraphCell)==0x1c);
static_assert(offsetof(GraphCell,Width)==8);
static_assert(offsetof(GraphCell,Height)==0xc);
static_assert(offsetof(GraphCell,Type)==0x10);
static_assert(offsetof(GraphCell,Component)==0x14);
static_assert(offsetof(GraphCell,Visited)==0x18);
struct CellGraph { std::uint8_t Pad0[0x10]; GraphCell* Cells; std::uint32_t Count; std::uint32_t Pad1c; std::uint32_t** Adjacency; };
static_assert(offsetof(CellGraph,Cells)==0x10);
static_assert(offsetof(CellGraph,Count)==0x18);
static_assert(offsetof(CellGraph,Adjacency)==0x20);
struct GraphArena { std::uint8_t* Data; std::uint32_t Capacity,Used; std::uint8_t Locked; };
static_assert(offsetof(GraphArena,Data)==0);
static_assert(offsetof(GraphArena,Capacity)==8);
static_assert(offsetof(GraphArena,Used)==0xc);
static_assert(offsetof(GraphArena,Locked)==0x10);
struct GraphComponent { std::int32_t Type; std::uint32_t Padding; std::uint32_t* Cells; std::uint32_t Area; std::uint8_t Flag,Pad15[3]; };
static_assert(sizeof(GraphComponent)==0x18);
static_assert(offsetof(GraphComponent,Type)==0);
static_assert(offsetof(GraphComponent,Cells)==8);
static_assert(offsetof(GraphComponent,Area)==0x10);
static_assert(offsetof(GraphComponent,Flag)==0x14);
struct ComponentResult { GraphArena* LinkArena; GraphArena* ComponentArena; GraphComponent* Components; std::uint32_t Count,Padding; std::uint32_t** Links; };
static_assert(offsetof(ComponentResult,LinkArena)==0);
static_assert(offsetof(ComponentResult,ComponentArena)==8);
static_assert(offsetof(ComponentResult,Components)==0x10);
static_assert(offsetof(ComponentResult,Count)==0x18);
static_assert(offsetof(ComponentResult,Links)==0x20);
std::uint32_t* Acquire_Graph_List() {
    auto* arena=reinterpret_cast<GraphArena*>(&engine::modes::Grid_Pools().Graph);
    if(arena->Locked || arena->Used>=arena->Capacity)throw std::length_error("Collision graph list arena exhausted");
    arena->Locked=1;
    auto* list=reinterpret_cast<std::uint32_t*>(arena->Data)+arena->Used;
    list[0]=0;
    return list;
}
void Append_Graph_Id(std::uint32_t* list,std::uint32_t id) {
    auto& arena=engine::modes::Grid_Pools().Graph;
    if(list[0]+1>=arena.Capacity-arena.Used)throw std::length_error("Collision graph list overflow");
    list[++list[0]]=id;
}
void Commit_Graph_List(std::uint32_t size) {
    auto* arena=reinterpret_cast<GraphArena*>(&engine::modes::Grid_Pools().Graph);
    if(arena->Locked) {
        if(size+1>arena->Capacity-arena->Used) arena->Used=arena->Capacity;
        else {arena->Locked=0;arena->Used+=size+1;}
    }
}
// 140631210: bone rotation/aiming state reached from object+f0.
struct AimState {
    std::uint8_t Pad_0[0x40];
    std::int32_t YawBone;
    std::int32_t PitchBone;
    float Angles[3];
    float TargetAngles[3];
    float TargetPosition[3];
    float StartTime;
    std::uint8_t Tracking;
    std::uint8_t Pad_71[0x1f];
    std::int32_t* Bones;
    std::uint8_t Pad_98[0x8];
    std::int8_t BoneCount;
    std::uint8_t Pad_a1[0x4f];
    std::int32_t SelectedBone;
    std::uint8_t Pad_f4[0x2];
    std::uint8_t AimAtPosition;
};
static_assert(offsetof(AimState,YawBone)==0x40);
static_assert(offsetof(AimState,PitchBone)==0x44);
static_assert(offsetof(AimState,Angles)==0x48);
static_assert(offsetof(AimState,TargetAngles)==0x54);
static_assert(offsetof(AimState,TargetPosition)==0x60);
static_assert(offsetof(AimState,StartTime)==0x6c);
static_assert(offsetof(AimState,Tracking)==0x70);
static_assert(offsetof(AimState,Bones)==0x90);
static_assert(offsetof(AimState,BoneCount)==0xa0);
static_assert(offsetof(AimState,SelectedBone)==0xf0);
static_assert(offsetof(AimState,AimAtPosition)==0xf6);
// 140631210: aiming limits and default orientation from object+298.
struct AimType {
    std::uint8_t Pad_0[0xb3];
    std::uint8_t YawOnly;
    std::uint8_t Pad_b4[0x4ec];
    float YawLimit;
    float PitchLimit;
    float Step;
    std::uint8_t Pad_5ac[0x8];
    float IdleAngles[3];
    float MovingAngles[3];
    std::uint8_t Pad_5cc[0x4];
    float MovingYawLimit;
    float MovingPitchLimit;
    std::uint8_t Pad_5d8[0x670];
    std::int32_t ProjectileCount;
};
static_assert(offsetof(AimType,YawOnly)==0xb3);
static_assert(offsetof(AimType,YawLimit)==0x5a0);
static_assert(offsetof(AimType,PitchLimit)==0x5a4);
static_assert(offsetof(AimType,Step)==0x5a8);
static_assert(offsetof(AimType,MovingYawLimit)==0x5d0);
static_assert(offsetof(AimType,MovingPitchLimit)==0x5d4);
static_assert(offsetof(AimType,IdleAngles)==0x5b4);
static_assert(offsetof(AimType,MovingAngles)==0x5c0);
static_assert(offsetof(AimType,ProjectileCount)==0xc48);
// Object fields used by 140631210; original name unknown.
struct AimObject {
    std::uint8_t Pad_0[0x78];
    float Position[3];
    std::uint8_t Pad_84[0xc];
    float Angles[3];
    std::uint8_t Pad_9c[0x54];
    AimState* Aim;
    std::uint8_t Pad_f8[0x1a0];
    AimType* Type;
    void* Model;
    std::uint8_t Pad_2a8[0x7c];
    std::int32_t ProjectileIndex;
};
static_assert(offsetof(AimObject,Position)==0x78);
static_assert(offsetof(AimObject,Angles)==0x90);
static_assert(offsetof(AimObject,Aim)==0xf0);
static_assert(offsetof(AimObject,Type)==0x298);
static_assert(offsetof(AimObject,Model)==0x2a0);
static_assert(offsetof(AimObject,ProjectileIndex)==0x324);
// Behavior owner link at 140631231.
struct AimBehavior {
    std::uint8_t Pad_0[0x28];
    AimObject* Object;
};
static_assert(offsetof(AimBehavior,Object)==0x28);
// Projectile type launch mode at 1406313b0.
struct ProjectileType {
    std::uint8_t Pad_0[0x1fe8];
    std::int32_t LaunchMode;
};
static_assert(offsetof(ProjectileType,LaunchMode)==0x1fe8);
struct AimMatrix { float Rows[3][4]; };
static_assert(sizeof(AimMatrix)==0x30);
static_assert(offsetof(AimMatrix,Rows)==0);
float Wrap_Aim(float degrees) { return ::Wrap_Degrees_180(degrees); }
float Min_SS(float a,float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a),_mm_set_ss(b))); }
float Max_SS(float a,float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a),_mm_set_ss(b))); }
void Aim_Default(AimBehavior* b,AimType* t,float* out) {
    std::memcpy(out,t->IdleAngles,12);
    if(leaf::Byte_D1_Of_Ptr_298_Or_Zero(b->Object) && (leaf::GameObject_Can_Move_OT(b->Object) || leaf::GameObjectClass_Is_Locomotor_State24_OI(b->Object))) std::memcpy(out,t->MovingAngles,12);
}
AimMatrix Aim_Identity() { AimMatrix m; std::memcpy(&m,engine::math::Identity_Affine_Data<0>(),sizeof m); return m; }

// Ribbon geometry emitted by 140159100, 0x24-byte output vertices.
struct RibbonVec { float X,Y,Z; };
static_assert(sizeof(RibbonVec)==12);
static_assert(offsetof(RibbonVec,X)==0);
static_assert(offsetof(RibbonVec,Y)==4);
static_assert(offsetof(RibbonVec,Z)==8);
struct RibbonPoint { std::uint8_t Pad0[0xc]; std::uint32_t Segments; std::uint8_t Pad10[0x1c]; };
static_assert(sizeof(RibbonPoint)==0x2c);
static_assert(offsetof(RibbonPoint,Segments)==0xc);
struct RibbonVertex { RibbonVec Position; RibbonVec Normal; std::uint32_t Color; float U,V; };
static_assert(sizeof(RibbonVertex)==0x24);
static_assert(offsetof(RibbonVertex,Position)==0);
static_assert(offsetof(RibbonVertex,Normal)==0xc);
static_assert(offsetof(RibbonVertex,Color)==0x18);
static_assert(offsetof(RibbonVertex,U)==0x1c);
static_assert(offsetof(RibbonVertex,V)==0x20);
struct RibbonState {
    std::uint8_t Pad0[0x48]; float Opacity;
    std::uint8_t Pad4c[0x14]; float Width; std::uint32_t Mode;
    float FadeStart,FadeEnd; std::uint32_t Unknown70; float Time;
    std::uint8_t Pad78[8]; std::uint32_t BaseVertex;
    std::uint8_t Pad84[4]; RibbonVec LastPosition;
    std::uint8_t Pad94[4]; game_stl::Vector<RibbonPoint> Points;
    std::uint32_t* Colors; std::uint8_t Padb8[0x10]; float* Times;
    std::uint8_t Padd0[0x10]; std::uint8_t* Flags;
    std::uint8_t Pade8[0x10]; game_stl::Vector<RibbonVec> Positions;
    game_stl::Vector<RibbonVec> Normals;
};
static_assert(offsetof(RibbonState,Opacity)==0x48);
static_assert(offsetof(RibbonState,Width)==0x60);
static_assert(offsetof(RibbonState,Mode)==0x64);
static_assert(offsetof(RibbonState,FadeStart)==0x68);
static_assert(offsetof(RibbonState,FadeEnd)==0x6c);
static_assert(offsetof(RibbonState,Time)==0x74);
static_assert(offsetof(RibbonState,BaseVertex)==0x80);
static_assert(offsetof(RibbonState,LastPosition)==0x88);
static_assert(offsetof(RibbonState,Points)==0x98);
static_assert(offsetof(RibbonState,Colors)==0xb0);
static_assert(offsetof(RibbonState,Times)==0xc8);
static_assert(offsetof(RibbonState,Flags)==0xe0);
static_assert(offsetof(RibbonState,Positions)==0xf8);
static_assert(offsetof(RibbonState,Normals)==0x110);
float Ribbon_Distance(const RibbonVec& a,const RibbonVec& b) {
    const float x=a.X-b.X,y=a.Y-b.Y,z=a.Z-b.Z;
    return std::sqrt((y*y+x*x)+z*z);
}
std::uint32_t Ribbon_Alpha(float opacity) {
    return static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(opacity*255.0f)))<<24;
}

// Hash/list layout in the composite copy at 14040d160.
struct CopyNode { CopyNode* Next; CopyNode* Prev; };
static_assert(offsetof(CopyNode,Next)==0);
static_assert(offsetof(CopyNode,Prev)==8);
struct CopyHash { std::uint64_t Policy; CopyNode* Head; std::uint64_t Size; game_stl::Vector<std::uint64_t> Buckets; std::uint64_t Mask; std::uint64_t Limit; };
static_assert(sizeof(CopyHash)==0x40);
static_assert(offsetof(CopyHash,Policy)==0);
static_assert(offsetof(CopyHash,Head)==8);
static_assert(offsetof(CopyHash,Size)==0x10);
static_assert(offsetof(CopyHash,Buckets)==0x18);
static_assert(offsetof(CopyHash,Mask)==0x30);
static_assert(offsetof(CopyHash,Limit)==0x38);
struct CopyTriple { std::uint32_t Words[3]; };
static_assert(sizeof(CopyTriple)==12);
static_assert(offsetof(CopyTriple,Words)==0);
struct CopyRecord68 { std::uint8_t Contents[0x68]; };
static_assert(sizeof(CopyRecord68)==0x68);
// Composite owner, original name unknown: exact fields copied by 14040d160.
struct CompositeCopy {
    game_stl::Vector<void*> Pointers;
    CopyHash IntegerVectors;
    union { LocomotorSubObject Path; };
    game_stl::Vector<CopyTriple> Triples;
    game_stl::Vector<CopyTriple> FlagPairs;
    game_stl::Vector<std::uint32_t> Words;
    game_stl::Vector<CopyRecord68> Records;
    CopyHash QuadHash100, QuadHash140, ByteHash;
    std::uint32_t Values1c0[4];
    game_stl::Vector<void*> Empty1d0,Empty1e8;
    std::uint32_t Values200[4];
    std::uint64_t Value210;
    std::uint32_t Value218;
    std::uint8_t Pad21c[4];
    LocomotorElement* Element;
    std::uint32_t Value228,Value22c;
    std::uint8_t Flag230,Pad231[3];
    std::uint32_t Values234[4];
    std::uint8_t Pad244[4];
    std::uint64_t Value248;
    std::uint32_t Value250,Value254;
    std::uint8_t Rectangle[0x20];
    ~CompositeCopy() {}
};
static_assert(offsetof(CompositeCopy,Pointers)==0x0);
static_assert(offsetof(CompositeCopy,IntegerVectors)==0x18);
static_assert(offsetof(CompositeCopy,Path)==0x58);
static_assert(offsetof(CompositeCopy,Triples)==0xa0);
static_assert(offsetof(CompositeCopy,FlagPairs)==0xb8);
static_assert(offsetof(CompositeCopy,Words)==0xd0);
static_assert(offsetof(CompositeCopy,Records)==0xe8);
static_assert(offsetof(CompositeCopy,QuadHash100)==0x100);
static_assert(offsetof(CompositeCopy,QuadHash140)==0x140);
static_assert(offsetof(CompositeCopy,ByteHash)==0x180);
static_assert(offsetof(CompositeCopy,Values1c0)==0x1c0);
static_assert(offsetof(CompositeCopy,Empty1d0)==0x1d0);
static_assert(offsetof(CompositeCopy,Empty1e8)==0x1e8);
static_assert(offsetof(CompositeCopy,Values200)==0x200);
static_assert(offsetof(CompositeCopy,Value210)==0x210);
static_assert(offsetof(CompositeCopy,Value218)==0x218);
static_assert(offsetof(CompositeCopy,Element)==0x220);
static_assert(offsetof(CompositeCopy,Value228)==0x228);
static_assert(offsetof(CompositeCopy,Value22c)==0x22c);
static_assert(offsetof(CompositeCopy,Flag230)==0x230);
static_assert(offsetof(CompositeCopy,Values234)==0x234);
static_assert(offsetof(CompositeCopy,Value248)==0x248);
static_assert(offsetof(CompositeCopy,Value250)==0x250);
static_assert(offsetof(CompositeCopy,Value254)==0x254);
static_assert(offsetof(CompositeCopy,Rectangle)==0x258);
void Initialize_Copy_Hash(CopyHash* dst,const CopyHash* src,std::uint64_t node_bytes) {
    dst->Policy=src->Policy; dst->Head=nullptr; dst->Size=0;
    auto* node=static_cast<CopyNode*>(reimpl::call<void*>(0x140769c58,node_bytes));
    node->Next=node; node->Prev=node; dst->Head=node;
    dst->Buckets.First=nullptr;dst->Buckets.Last=nullptr;dst->Buckets.End=nullptr;
    dst->Mask=src->Mask;dst->Limit=src->Limit;
    leaf::Assign_Qword_Storage_KO(&dst->Buckets,static_cast<std::uint64_t>(src->Buckets.Last-src->Buckets.First),reinterpret_cast<std::uintptr_t>(dst->Head));
}

// 140520060: trivial 40-byte sort record; key is the last float.
struct SortRecord { std::uint8_t Payload[0x24]; float Key; };
static_assert(sizeof(SortRecord)==0x28);
static_assert(offsetof(SortRecord,Key)==0x24);
struct PartitionResult { SortRecord* First; SortRecord* Last; };
static_assert(offsetof(PartitionResult,First)==0);
static_assert(offsetof(PartitionResult,Last)==8);
void Swap_Record(SortRecord* a,SortRecord* b) { const SortRecord saved=*a; *a=*b; *b=saved; }
// 1404241b0: 12-byte samples at +a0, with writable fallback sample.
struct CurveSample { std::uint32_t Unknown0; float Value; std::uint32_t Unknown8; };
static_assert(sizeof(CurveSample)==12);
static_assert(offsetof(CurveSample,Value)==4);
struct CurveOwner { std::uint8_t Pad0[0xa0]; game_stl::Vector<CurveSample> Samples; };
static_assert(offsetof(CurveOwner,Samples)==0xa0);
CurveSample* Sample_At(CurveOwner* v,std::uint64_t index) {
    if(index<static_cast<std::uint64_t>(v->Samples.Last-v->Samples.First)) return v->Samples.First+index;
    return reimpl::at<CurveSample>(0x140b2f130);
}

// RTTI LandPathFinderClass, vtable 1408a3580; teardown at 14059fb60.
struct LandPathFinder {
    void* Vtable;
    std::uint8_t BaseContainers[0x40];
    std::uint8_t Records48[0x18];
    std::uint8_t Pad_60[0x8];
    game_stl::Vector<std::uint32_t> Costs68;
    game_stl::Vector<std::uint32_t> Costs80;
    std::uint8_t Pad_98[0x8];
    std::uint8_t BuffersA0[0x50];
    game_stl::Vector<std::uint32_t> CostsF0;
    std::uint8_t Pad_108[0x5c];
    std::uint8_t Active;
    std::uint8_t Pad_165[0x3];
    game_stl::Vector<void*> Pointers168;
};
static_assert(offsetof(LandPathFinder,Vtable)==0x0);
static_assert(offsetof(LandPathFinder,BaseContainers)==0x8);
static_assert(offsetof(LandPathFinder,Records48)==0x48);
static_assert(offsetof(LandPathFinder,Costs68)==0x68);
static_assert(offsetof(LandPathFinder,Costs80)==0x80);
static_assert(offsetof(LandPathFinder,BuffersA0)==0xa0);
static_assert(offsetof(LandPathFinder,CostsF0)==0xf0);
static_assert(offsetof(LandPathFinder,Active)==0x164);
static_assert(offsetof(LandPathFinder,Pointers168)==0x168);

// 14013296c checks this geometry save flag.
struct GeometrySave {
    std::uint8_t Pad_0[0x224];
    std::uint8_t SaveEnabled;
};
static_assert(offsetof(GeometrySave,SaveEnabled)==0x224);
struct SplineLink { void* Reserved0; SplineLink* Next; void* Reserved10; std::uint8_t* Value; };
static_assert(offsetof(SplineLink,Next)==8);
static_assert(offsetof(SplineLink,Value)==0x18);
// 140132370: chunked asset state, geometry array, and intrusive spline list.
struct AssetSave {
    std::uint8_t Pad_0[0x10];
    std::uint32_t Saved10;
    std::uint32_t Saved14;
    std::uint8_t Pad_18[0x8];
    std::uint32_t* Indices;
    std::int32_t IndexCount;
    std::uint8_t Pad_2c[0xa4];
    std::int32_t RecordCount;
    std::uint8_t Pad_d4[0x14];
    game_stl::String Name;
    std::uint32_t Saved108;
    std::uint32_t Triple10c[3];
    std::uint8_t Pad_118[0xc];
    std::uint8_t Flag124;
    std::uint8_t Pad_125[0xb];
    GeometrySave** Geometry;
    std::int32_t GeometryCount;
    std::uint8_t Pad_13c[0x3c];
    SplineLink SplineHead;
    std::uint8_t Pad_198[0x68];
    std::uint32_t Saved200;
    std::uint32_t Saved204;
    std::uint8_t Pad_208[0x18];
    game_stl::String Name220;
    game_stl::String Name240;
    game_stl::String Name260;
    std::uint32_t Values280[4];
    std::uint32_t Values290[4];
    std::uint32_t Triple2a0[3];
    std::uint8_t Pad_2ac[0x4];
    std::uint32_t Triple2b0[3];
    std::uint8_t Pad_2bc[0x4];
    std::uint32_t Saved2c0;
    std::uint32_t Saved2c4;
    std::uint32_t Saved2c8;
    std::uint32_t Saved2cc;
    std::uint8_t Pad_2d0[0x4];
    std::uint32_t Saved2d4;
    std::uint8_t Pad_2d8[0x4];
    std::uint32_t Saved2dc;
};
static_assert(offsetof(AssetSave,Saved10)==0x10);
static_assert(offsetof(AssetSave,Saved14)==0x14);
static_assert(offsetof(AssetSave,Indices)==0x20);
static_assert(offsetof(AssetSave,IndexCount)==0x28);
static_assert(offsetof(AssetSave,RecordCount)==0xd0);
static_assert(offsetof(AssetSave,Name)==0xe8);
static_assert(offsetof(AssetSave,Saved108)==0x108);
static_assert(offsetof(AssetSave,Triple10c)==0x10c);
static_assert(offsetof(AssetSave,Flag124)==0x124);
static_assert(offsetof(AssetSave,Geometry)==0x130);
static_assert(offsetof(AssetSave,GeometryCount)==0x138);
static_assert(offsetof(AssetSave,SplineHead)==0x178);
static_assert(offsetof(AssetSave,Saved200)==0x200);
static_assert(offsetof(AssetSave,Saved204)==0x204);
static_assert(offsetof(AssetSave,Name220)==0x220);
static_assert(offsetof(AssetSave,Name240)==0x240);
static_assert(offsetof(AssetSave,Name260)==0x260);
static_assert(offsetof(AssetSave,Values280)==0x280);
static_assert(offsetof(AssetSave,Values290)==0x290);
static_assert(offsetof(AssetSave,Triple2a0)==0x2a0);
static_assert(offsetof(AssetSave,Triple2b0)==0x2b0);
static_assert(offsetof(AssetSave,Saved2c0)==0x2c0);
static_assert(offsetof(AssetSave,Saved2c4)==0x2c4);
static_assert(offsetof(AssetSave,Saved2c8)==0x2c8);
static_assert(offsetof(AssetSave,Saved2cc)==0x2cc);
static_assert(offsetof(AssetSave,Saved2d4)==0x2d4);
static_assert(offsetof(AssetSave,Saved2dc)==0x2dc);

// 140664c00: pointer ranges, bitsets, and fixed state record.
struct SavedRanges {
    std::uint8_t Pad_0[0x10];
    std::uint64_t SavedIdentity;
    std::uint8_t Range18[0x18];
    std::uint8_t Range30[0x18];
    std::uint8_t Range48[0x18];
    std::uint8_t Range60[0x30];
    std::uint8_t Range90[0x30];
    std::uint8_t Pad_c0[0x60];
    AnimationBits Bits120;
    AnimationBits Bits130;
    AnimationBits Bits140;
    AnimationBits Bits150;
    std::uint8_t Pad_160[0x10];
    AnimationBits Bits170;
    std::uint8_t Pad_180[0x50];
    std::uint64_t Saved1d0;
    std::uint8_t SavedRecord[0x2c];
    std::uint8_t Flag204;
    std::uint8_t Flag205;
    std::uint8_t Flag206;
};
static_assert(offsetof(SavedRanges,SavedIdentity)==0x10);
static_assert(offsetof(SavedRanges,Range18)==0x18);
static_assert(offsetof(SavedRanges,Range30)==0x30);
static_assert(offsetof(SavedRanges,Range48)==0x48);
static_assert(offsetof(SavedRanges,Range60)==0x60);
static_assert(offsetof(SavedRanges,Range90)==0x90);
static_assert(offsetof(SavedRanges,Bits120)==0x120);
static_assert(offsetof(SavedRanges,Bits130)==0x130);
static_assert(offsetof(SavedRanges,Bits140)==0x140);
static_assert(offsetof(SavedRanges,Bits150)==0x150);
static_assert(offsetof(SavedRanges,Bits170)==0x170);
static_assert(offsetof(SavedRanges,Saved1d0)==0x1d0);
static_assert(offsetof(SavedRanges,SavedRecord)==0x1d8);
static_assert(offsetof(SavedRanges,Flag204)==0x204);
static_assert(offsetof(SavedRanges,Flag205)==0x205);
static_assert(offsetof(SavedRanges,Flag206)==0x206);

// 14044c120 serializes these option flags/dwords; original class name unknown.
struct SavedOptions {
    std::uint8_t Enabled;
    std::uint8_t Pad_1[0x1];
    std::uint8_t Saved_2;
    std::uint8_t Pad_3[0x1];
    std::uint32_t Saved_4;
    std::uint32_t Saved_8;
    std::uint8_t Saved_c;
    std::uint8_t Saved_d;
    std::uint8_t Saved_e;
    std::uint8_t Saved_f;
    std::uint8_t Saved_10;
    std::uint8_t Pad_11[0x3];
    std::uint32_t Saved_14;
    std::uint32_t Saved_18;
    std::uint32_t Saved_1c;
    std::uint8_t Saved_20;
    std::uint8_t Saved_21;
    std::uint8_t Saved_22;
    std::uint8_t Pad_23[0x2d];
    std::uint32_t Saved_50;
    std::uint32_t Saved_54;
    std::uint8_t Saved_58;
    std::uint8_t Saved_59;
    std::uint8_t Saved_5a;
    std::uint8_t Saved_5b;
    std::uint32_t Saved_5c;
    std::uint32_t Saved_60;
    std::uint32_t Saved_64;
    std::uint8_t Saved_68;
    std::uint8_t Saved_69;
    std::uint8_t Pad_6a[0x2];
    std::uint32_t Saved_6c;
    std::uint32_t Saved_70;
    std::uint32_t Saved_74;
    std::uint32_t Saved_78;
    std::uint32_t Saved_7c;
    std::uint8_t Saved_80;
    std::uint8_t Saved_81;
    std::uint8_t Saved_82;
    std::uint8_t Saved_83;
};
static_assert(offsetof(SavedOptions,Enabled)==0x0);
static_assert(offsetof(SavedOptions,Saved_2)==0x2);
static_assert(offsetof(SavedOptions,Saved_4)==0x4);
static_assert(offsetof(SavedOptions,Saved_8)==0x8);
static_assert(offsetof(SavedOptions,Saved_c)==0xc);
static_assert(offsetof(SavedOptions,Saved_d)==0xd);
static_assert(offsetof(SavedOptions,Saved_e)==0xe);
static_assert(offsetof(SavedOptions,Saved_f)==0xf);
static_assert(offsetof(SavedOptions,Saved_10)==0x10);
static_assert(offsetof(SavedOptions,Saved_14)==0x14);
static_assert(offsetof(SavedOptions,Saved_18)==0x18);
static_assert(offsetof(SavedOptions,Saved_1c)==0x1c);
static_assert(offsetof(SavedOptions,Saved_20)==0x20);
static_assert(offsetof(SavedOptions,Saved_21)==0x21);
static_assert(offsetof(SavedOptions,Saved_22)==0x22);
static_assert(offsetof(SavedOptions,Saved_50)==0x50);
static_assert(offsetof(SavedOptions,Saved_54)==0x54);
static_assert(offsetof(SavedOptions,Saved_58)==0x58);
static_assert(offsetof(SavedOptions,Saved_59)==0x59);
static_assert(offsetof(SavedOptions,Saved_5a)==0x5a);
static_assert(offsetof(SavedOptions,Saved_5b)==0x5b);
static_assert(offsetof(SavedOptions,Saved_5c)==0x5c);
static_assert(offsetof(SavedOptions,Saved_60)==0x60);
static_assert(offsetof(SavedOptions,Saved_64)==0x64);
static_assert(offsetof(SavedOptions,Saved_68)==0x68);
static_assert(offsetof(SavedOptions,Saved_69)==0x69);
static_assert(offsetof(SavedOptions,Saved_6c)==0x6c);
static_assert(offsetof(SavedOptions,Saved_70)==0x70);
static_assert(offsetof(SavedOptions,Saved_74)==0x74);
static_assert(offsetof(SavedOptions,Saved_78)==0x78);
static_assert(offsetof(SavedOptions,Saved_7c)==0x7c);
static_assert(offsetof(SavedOptions,Saved_80)==0x80);
static_assert(offsetof(SavedOptions,Saved_81)==0x81);
static_assert(offsetof(SavedOptions,Saved_82)==0x82);
static_assert(offsetof(SavedOptions,Saved_83)==0x83);

// Dialog event: kind at 0, string payload at 8 (1400c7004/1400c70ea).
struct DialogEvent { std::int32_t Kind; std::uint32_t Reserved; game_stl::String Name; };
static_assert(offsetof(DialogEvent, Kind)==0);
static_assert(offsetof(DialogEvent, Name)==8);
// Font raster metrics read by 140270500.
struct FontMetrics { std::uint8_t Pad0[0xc]; std::int32_t Height; std::uint8_t Pad10[0x78]; std::int32_t Tracking; std::int16_t Space; };
static_assert(offsetof(FontMetrics, Height)==0xc);
static_assert(offsetof(FontMetrics, Tracking)==0x88);
static_assert(offsetof(FontMetrics, Space)==0x8c);
// 123 owned allocations at offsets 0..3d0, released by 140516cd0.
struct AllocationTable { void* Blocks[123]; };
static_assert(offsetof(AllocationTable, Blocks)==0);
static_assert(sizeof(AllocationTable)==0x3d8);
// Player/faction fields used by 14048d900.
struct PlayerFaction { std::uint8_t Pad0[0x68]; void* Faction; };
struct PlayerOwner { std::uint8_t Pad0[0x58]; std::int32_t Owner; };
struct OwnerIndex { std::uint8_t Pad0[0xc]; std::int32_t Index; };
static_assert(offsetof(PlayerFaction,Faction)==0x68);
static_assert(offsetof(PlayerOwner,Owner)==0x58);
static_assert(offsetof(OwnerIndex,Index)==0xc);
// Every microchunk operation is evaluated, even after a write fails.
void Micro(ChunkWriterClass* w, std::uint8_t id, const void* data, std::int32_t bytes, bool& ok) {
    ok &= w->Begin_Micro_Chunk(id); ok &= w->Write(data,bytes,nullptr); ok &= w->End_Micro_Chunk();
}
}
namespace leaf {
void Handle_Mouse_Pointer_Event_PV(void* event) {
    auto* e=static_cast<DialogEvent*>(event);
    if(e->Kind==0) { Close_Mouse_Pointer_Dialog(); return; }
    if(e->Kind==1) {
        if(e->Name.Size==15 && std::memcmp(e->Name.c_str(),"IDC_BACK_BUTTON",15)==0) Close_Mouse_Pointer_Dialog();
        return;
    }
    if(e->Kind!=12) return;
    game_stl::String name;
    name.Pointer=static_cast<char*>(reimpl::call<void*>(0x140769c58,std::uint64_t{32}));
    name.Size=25; name.Capacity=31;
    std::memcpy(name.Pointer,"IDC_MOUSE_POINTER_LISTBOX",25); name.Pointer[25]=0;
    const auto index=engine::ui::Selected_Named_Listbox_Row_Id(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a118ec),&name);
    game_stl::Tidy(&name);
    auto& old=*reimpl::at<std::int32_t>(0x140a118f0);
    if(old!=index) {
        old=index;
        if(static_cast<std::uint32_t>(index)<=52) {
            void* cursor=engine::input::Get_Cursor_Manager();
            Select_Cursor_PO(cursor,index,0);
        }
    }
}
REIMPL_REPLACE(0x1400c7000,leaf::Handle_Mouse_Pointer_Event_PV);
void Compile_Shader_Paths_PV(void* self,const char* directory,const char* extension) {
    auto* paths=static_cast<game_stl::Vector<game_stl::String>*>(self);
    for(std::uint32_t i=0; i<paths->size(); ++i) {
        // Original frame has 0x110 bytes before the two 0x100 splitpath outputs.
        char output[0x110], base[0x100], suffix[0x100];
        foundation::Split_Path(paths->First[i].c_str(),static_cast<char*>(nullptr),static_cast<char*>(nullptr),base,suffix);
        std::strcpy(output,directory);
        std::memcpy(output+std::strlen(output),"\\\000",2);
        std::strcat(output,base); std::strcat(output,extension);
        Write_Art_Process_Log_PN(reimpl::at<const char>(0x14084ea20),paths->First[i].c_str());
        reimpl::original<std::uintptr_t(*)(const char*,const char*)>(0x14013f1c0)(paths->First[i].c_str(),output);
    }
}
REIMPL_REPLACE(0x1401bc520,leaf::Compile_Shader_Paths_PV);
void* Rasterize_Font_Text_PV(void* self,const void* text,std::uint32_t* width) {
 return engine::text::Rasterize_Text(self,text,width);
}
REIMPL_REPLACE(0x140270500,leaf::Rasterize_Font_Text_PV);
void Release_Allocation_Table_PV(void* self) {
    foundation::Release_Property_Indexes(self);
}
REIMPL_REPLACE(0x140516cd0,leaf::Release_Allocation_Table_PV);
bool Different_Main_Faction_PV(void*,void* object,void* other) {
    if(!object || !other) return false;
    auto* id=static_cast<OwnerIndex*>(Get_Cached_Owner_Value_KR(other));
    if(!id)return false;
    auto* player=static_cast<PlayerFaction*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),id->Index));
    if(!player || id->Index==static_cast<PlayerOwner*>(object)->Owner) return false;
    // Short-circuit order and fresh owner lookup for each faction are intentional.
    constexpr const char* labels[]={"Rebel","Empire","Underworld"};
    for(int i=0;i<3;++i) {
        game_stl::String source; game_stl::Construct_Empty(&source);
        source.Size=std::strlen(labels[i]); std::memcpy(source.Buffer,labels[i],source.Size+1);
        auto* owner=static_cast<PlayerFaction*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),static_cast<PlayerOwner*>(object)->Owner));
        void* faction=Find_Named_Element_Entry((&engine::factions::Primary()),&source);
        bool match=false;
        if(owner && faction && owner->Faction==faction) {
            for(int j=0;j<3;++j) { if(j==i) continue;
                game_stl::String target; game_stl::Construct_Empty(&target);
                target.Size=std::strlen(labels[j]); std::memcpy(target.Buffer,labels[j],target.Size+1);
                void* candidate=Find_Named_Element_Entry((&engine::factions::Primary()),&target);
                match=candidate && player->Faction==candidate;
                game_stl::Tidy(&target);
                if(match) break;
            }
        }
        game_stl::Tidy(&source);
        if(match) return true;
    }
    return false;
}
REIMPL_REPLACE(0x14048d900,leaf::Different_Main_Faction_PV);
}

namespace leaf {
bool Save_Options_PV(void* self,void* stream) {
    auto* v=static_cast<SavedOptions*>(self); auto* w=static_cast<ChunkWriterClass*>(stream);
    if(!v->Enabled) return true;
    if(!w) return false;
    bool ok=true;
    Micro(w,1,&v->Saved_f,1,ok);
    Micro(w,2,&v->Saved_d,1,ok);
    Micro(w,3,&v->Saved_c,1,ok);
    Micro(w,4,&v->Saved_4,4,ok);
    Micro(w,5,&v->Saved_8,4,ok);
    Micro(w,6,&v->Saved_2,1,ok);
    Micro(w,7,&v->Saved_e,1,ok);
    Micro(w,8,&v->Saved_21,1,ok);
    Micro(w,9,&v->Saved_20,1,ok);
    Micro(w,10,&v->Saved_14,4,ok);
    Micro(w,11,&v->Saved_18,4,ok);
    Micro(w,12,&v->Saved_1c,4,ok);
    Micro(w,13,&v->Saved_22,1,ok);
    Micro(w,14,&v->Saved_68,1,ok);
    Micro(w,15,&v->Saved_69,1,ok);
    Micro(w,16,&v->Saved_6c,4,ok);
    ok &= w->Begin_Micro_Chunk(17);
    ok &= w->Write(&v->Saved_5c,4,nullptr);
    ok &= w->Write(&v->Saved_60,4,nullptr);
    ok &= w->Write(&v->Saved_64,4,nullptr);
    ok &= w->End_Micro_Chunk();
    Micro(w,18,&v->Saved_80,1,ok);
    Micro(w,19,&v->Saved_70,4,ok);
    Micro(w,20,&v->Saved_74,4,ok);
    Micro(w,21,&v->Saved_78,4,ok);
    Micro(w,22,&v->Saved_7c,4,ok);
    Micro(w,29,&v->Saved_50,4,ok);
    Micro(w,30,&v->Saved_54,4,ok);
    Micro(w,23,&v->Saved_58,1,ok);
    Micro(w,24,&v->Saved_59,1,ok);
    Micro(w,25,&v->Saved_5a,1,ok);
    Micro(w,26,&v->Saved_5b,1,ok);
    Micro(w,27,&v->Saved_81,1,ok);
    Micro(w,28,&v->Saved_82,1,ok);
    Micro(w,31,&v->Saved_10,1,ok);
    Micro(w,32,&v->Saved_83,1,ok);
    return ok;
}
REIMPL_REPLACE(0x14044c120,leaf::Save_Options_PV);
}
namespace leaf {
bool Save_Ranges_And_Bitsets_PV(void* self,void* stream) {
    auto* v=static_cast<SavedRanges*>(self); auto* w=static_cast<ChunkWriterClass*>(stream);
    bool ok=w->Begin_Chunk(0); std::uint64_t identity=reinterpret_cast<std::uintptr_t>(self);
    Micro(w,1,&identity,8,ok); foundation::note_saved_identity(identity);
    Micro(w,2,&v->SavedIdentity,8,ok); Micro(w,3,&v->Saved1d0,8,ok); Micro(w,4,v->SavedRecord,0x2c,ok);
    Micro(w,13,&v->Flag204,1,ok); Micro(w,14,&v->Flag205,1,ok); Micro(w,15,&v->Flag206,1,ok);
    ok &= w->End_Chunk();
    ok &= Save_Pointer_Range_CR(w,v->Range18,5,nullptr,0)!=0;
    ok &= Save_Pointer_Range_CR(w,v->Range48,6,nullptr,0)!=0;
    ok &= Save_Pointer_Range_CR(w,v->Range60,7,nullptr,0)!=0;
    ok &= Save_Pointer_Range_CR(w,v->Range90,8,nullptr,0)!=0;
    ok &= Save_Pointer_Range_CR(w,v->Range30,16,nullptr,0)!=0;
    ok &= w->Begin_Chunk(9);
    { std::int32_t count=v->Bits120.BitCount; Micro(w,7,&count,4,ok); }
    ok &= w->Begin_Micro_Chunk(8);
    { const auto bytes=animation_bits_bytes(&v->Bits120); const void* data=animation_bits_data(&v->Bits120); ok &= w->Write(data,bytes,nullptr); }
    ok &= w->End_Micro_Chunk(); ok &= w->End_Chunk();
    ok &= w->Begin_Chunk(10);
    { std::int32_t count=v->Bits140.BitCount; Micro(w,7,&count,4,ok); }
    ok &= w->Begin_Micro_Chunk(8);
    { const auto bytes=animation_bits_bytes(&v->Bits140); const void* data=animation_bits_data(&v->Bits140); ok &= w->Write(data,bytes,nullptr); }
    ok &= w->End_Micro_Chunk(); ok &= w->End_Chunk();
    ok &= w->Begin_Chunk(11);
    { std::int32_t count=v->Bits150.BitCount; Micro(w,7,&count,4,ok); }
    ok &= w->Begin_Micro_Chunk(8);
    { const auto bytes=animation_bits_bytes(&v->Bits150); const void* data=animation_bits_data(&v->Bits150); ok &= w->Write(data,bytes,nullptr); }
    ok &= w->End_Micro_Chunk(); ok &= w->End_Chunk();
    ok &= w->Begin_Chunk(12);
    { std::int32_t count=v->Bits170.BitCount; Micro(w,7,&count,4,ok); }
    ok &= w->Begin_Micro_Chunk(8);
    { const auto bytes=animation_bits_bytes(&v->Bits170); const void* data=animation_bits_data(&v->Bits170); ok &= w->Write(data,bytes,nullptr); }
    ok &= w->End_Micro_Chunk(); ok &= w->End_Chunk();
    ok &= w->Begin_Chunk(17);
    { std::int32_t count=v->Bits130.BitCount; Micro(w,7,&count,4,ok); }
    ok &= w->Begin_Micro_Chunk(8);
    { const auto bytes=animation_bits_bytes(&v->Bits130); const void* data=animation_bits_data(&v->Bits130); ok &= w->Write(data,bytes,nullptr); }
    ok &= w->End_Micro_Chunk(); ok &= w->End_Chunk();
    return ok;
}
REIMPL_REPLACE(0x140664c00,leaf::Save_Ranges_And_Bitsets_PV);
}
namespace leaf {
bool Save_Asset_State_PV(void* self,void* stream) {
    auto* v=static_cast<AssetSave*>(self); auto* w=static_cast<ChunkWriterClass*>(stream);
    std::int32_t count=v->IndexCount, records=v->RecordCount;
    bool ok=w->Begin_Chunk(0);
    Micro(w,0,&v->Saved10,4,ok); Micro(w,1,&v->Saved14,4,ok);
    Micro(w,4,&count,4,ok); Micro(w,5,&records,4,ok); Micro(w,15,&v->Saved108,4,ok);
    ok &= w->Begin_Micro_Chunk(16);
    ok &= w->Write(&v->Triple10c[0],4,nullptr); ok &= w->Write(&v->Triple10c[1],4,nullptr); ok &= w->Write(&v->Triple10c[2],4,nullptr);
    ok &= w->End_Micro_Chunk();
    ok &= w->Begin_Micro_Chunk(14); ok &= w->Write_String(v->Name.c_str(),nullptr); ok &= w->End_Micro_Chunk();
    Micro(w,17,&v->Flag124,1,ok); Micro(w,21,&v->Saved200,4,ok); Micro(w,22,&v->Saved204,4,ok);
    Micro(w,23,&v->Saved2c0,4,ok); Micro(w,32,&v->Saved2c4,4,ok); Micro(w,24,&v->Saved2c8,4,ok); Micro(w,25,&v->Saved2cc,4,ok);
    ok &= w->Begin_Micro_Chunk(26);
    for(int i=0;i<3;++i) ok &= w->Write(&v->Triple2a0[i],4,nullptr);
    ok &= w->End_Micro_Chunk();
    ok &= w->Begin_Micro_Chunk(27);
    for(int i=0;i<3;++i) ok &= w->Write(&v->Triple2b0[i],4,nullptr);
    ok &= w->End_Micro_Chunk();
    ok &= w->Begin_Micro_Chunk(29); ok &= w->Write_String(v->Name220.c_str(),nullptr); ok &= w->End_Micro_Chunk();
    ok &= w->Begin_Micro_Chunk(30); ok &= w->Write_String(v->Name240.c_str(),nullptr); ok &= w->End_Micro_Chunk();
    ok &= w->Begin_Micro_Chunk(31); ok &= w->Write_String(v->Name260.c_str(),nullptr); ok &= w->End_Micro_Chunk();
    Micro(w,34,&v->Saved2dc,4,ok); Micro(w,33,&v->Saved2d4,4,ok); ok &= w->End_Chunk();
    ok &= w->Begin_Chunk(7);
    reimpl::original<bool(*)(void*,ChunkWriterClass*)>(0x14015de50)(v->Values280,w);
    ok &= w->End_Chunk(); ok &= w->Begin_Chunk(8);
    reimpl::original<bool(*)(void*,ChunkWriterClass*)>(0x14015de50)(v->Values290,w);
    ok &= w->End_Chunk(); ok &= w->Begin_Chunk(5);
    const auto bytes=static_cast<std::int32_t>(static_cast<std::uint32_t>(count)*4);
    auto* indices=static_cast<std::uint32_t*>(reimpl::call<void*>(0x140769c9c,static_cast<std::int64_t>(bytes)));
    for(std::int32_t i=0;i<count;++i) indices[i]=v->Indices[i];
    ok &= w->Write(indices,bytes,nullptr); ok &= w->End_Chunk();
    reimpl::call<void>(0x140769c94,indices);
    ok &= Write_Object_Records_LH(v,w,records); ok &= w->Begin_Chunk(6);
    for(std::int32_t i=0;i<v->GeometryCount;++i) if(v->Geometry[i]->SaveEnabled) ok &= Save_Geometry_State_KV(v->Geometry[i],w);
    ok &= w->End_Chunk(); ok &= w->Begin_Chunk(9);
    for(auto* node=v->SplineHead.Next;node!=&v->SplineHead;node=node->Next) {
        auto* value=node->Value;
        const auto size=reimpl::original<std::int64_t(*)(const void*)>(0x14022fe40)(value ? value+0x10 : reinterpret_cast<void*>(0x20));
        if(static_cast<std::int32_t>(size)>=3) ok &= Save_Spline_Owner_LI(value ? value-0x10 : nullptr,w);
    }
    ok &= w->End_Chunk(); return ok;
}
REIMPL_REPLACE(0x140132370,leaf::Save_Asset_State_PV);
}
namespace leaf {
void Destroy_Land_Pathfinder_PV(void* self) {
    auto* v=static_cast<LandPathFinder*>(self); engine::modes::Install_Land_Pathfinder_Table(v);
    Clear_Path_Attachments_PN(v); v->Active=0;
    if(v->Pointers168.First) game_stl::Free_Storage(&v->Pointers168);
    if(v->CostsF0.First) game_stl::Free_Storage(&v->CostsF0);
    reimpl::original<void(*)(void*)>(0x14059fab0)(v->BuffersA0);
    if(v->Costs80.First) game_stl::Free_Storage(&v->Costs80);
    if(v->Costs68.First) game_stl::Free_Storage(&v->Costs68);
    foundation::Tidy_Trivial_Vector24(v->Records48);
    leaf_gg::Tidy_Vector8_At_20_Then_Vector18_At_0(v->BaseContainers);
}
REIMPL_REPLACE(0x14059fb60,leaf::Destroy_Land_Pathfinder_PV);
}
namespace leaf {
void* Partition_Descending_Records_PV(void* result,void* first,void* last,std::uint8_t predicate) {
    auto* out=static_cast<PartitionResult*>(result);
    auto* lo=static_cast<SortRecord*>(first); auto* hi=static_cast<SortRecord*>(last);
    auto* pivot=lo+((hi-lo)>>1); const auto length=(hi-lo)-1;
    // The comparator object is unused by the recovered median helper.
    (void)predicate;
    auto median=Sort_Three_Records_By_Key24_GA;
    if(length<41) median(lo,pivot,hi-1);
    else { const auto step=(length+1)>>3;
        median(lo,lo+step,lo+step*2); median(pivot-step,pivot,pivot+step);
        median(hi-step*2-1,hi-step-1,hi-1); median(lo+step,pivot,hi-step-1);
    }
    auto* equal_end=pivot+1;
    while(lo<pivot && !((pivot-1)->Key>pivot->Key) && !(pivot->Key>(pivot-1)->Key)) --pivot;
    while(equal_end<hi && !(equal_end->Key>pivot->Key) && !(pivot->Key>equal_end->Key)) ++equal_end;
    auto* right=equal_end; auto* left=pivot;
    for(;;) {
        for(;right<hi;++right) {
            if(pivot->Key>right->Key) continue;
            if(right->Key>pivot->Key) break;
            if(equal_end!=right) Swap_Record(equal_end,right);
            ++equal_end;
        }
        for(;lo<left;--left) {
            auto* candidate=left-1;
            if(candidate->Key>pivot->Key) continue;
            if(pivot->Key>candidate->Key) break;
            --pivot; if(pivot!=candidate) Swap_Record(pivot,candidate);
        }
        if(left==lo) {
            if(right==hi) {out->First=pivot;out->Last=equal_end;return out;}
            if(equal_end!=right) Swap_Record(pivot,equal_end);
            ++equal_end; Swap_Record(pivot,right); ++pivot; ++right;
        } else {
            --left;
            if(right==hi) {
                --pivot; if(left!=pivot) Swap_Record(left,pivot);
                --equal_end; Swap_Record(pivot,equal_end);
            } else { Swap_Record(right,left); ++right; }
        }
    }
}
REIMPL_REPLACE(0x140520060,leaf::Partition_Descending_Records_PV);
void Linearize_Curve_Runs_PV(void* self) {
    auto* v=static_cast<CurveOwner*>(self);
    const float interval=engine::pathfinding::Path_Sample_Interval();
    const auto count=static_cast<std::uint32_t>(v->Samples.Last-v->Samples.First);
    std::uint64_t index=0;
    if(count<=1) return;
    do {
        auto* first=v->Samples.First;
        const auto bound=static_cast<std::uint64_t>(v->Samples.Last-first);
        auto cached=[&](std::uint64_t i) {return i<bound ? first+i : reimpl::at<CurveSample>(0x140b2f130);};
        const auto start=static_cast<std::uint32_t>(index);
        const float initial=cached(index)->Value;
        const auto next=start+1;
        float slope=(cached(next)->Value-initial)/interval;
        index=static_cast<std::uint32_t>(start+2);
        bool broken=false;
        if(static_cast<std::uint32_t>(index)<count && count-static_cast<std::uint32_t>(index)>3) {
            std::uint32_t distance=4;
            do {
                const auto base=static_cast<std::uint32_t>(index);
                for(std::uint32_t k=0;k<4;++k) {
                    const float value=cached(static_cast<std::uint32_t>(base+k))->Value;
                    const float new_slope=(value-initial)/(static_cast<float>(distance-2+k)*interval);
                    if((value>0 && initial<0) || (value<0 && initial>0) ||
                       ((value>0 || initial>0) && new_slope<slope) ||
                       ((value<0 || initial<0) && slope<new_slope)) {
                        index=static_cast<std::uint32_t>(base+k); broken=true; break;
                    }
                    slope=new_slope;
                }
                if(broken) break;
                index=static_cast<std::uint32_t>(base+4); distance+=4;
            } while(static_cast<std::uint32_t>(index)<count-3);
        }
        if(!broken && static_cast<std::uint32_t>(index)<count) {
            do {
                const float value=cached(index)->Value;
                const float new_slope=(value-initial)/(static_cast<float>(static_cast<std::uint32_t>(index)-start)*interval);
                if((value>0 && initial<0) || (value<0 && initial>0) ||
                   ((value>0 || initial>0) && new_slope<slope) ||
                   ((value<0 || initial<0) && slope<new_slope)) break;
                index=static_cast<std::uint32_t>(index+1); slope=new_slope;
            } while(static_cast<std::uint32_t>(index)<count);
        }
        const auto stop=static_cast<std::uint32_t>(index);
        const auto end=stop-1;
        const float final_value=Sample_At(v,end)->Value;
        for(std::uint32_t i=next;i<=end;++i) {
            Sample_At(v,i)->Value=(final_value-initial)*(static_cast<float>(i-start)/static_cast<float>(end-start))+initial;
        }
        index=end;
        if(stop>=count) break;
    } while(true);
}
REIMPL_REPLACE(0x1404241b0,leaf::Linearize_Curve_Runs_PV);
}
namespace leaf {
void* Copy_Composite_State_PV(void* self,const void* source) {
    auto* v=static_cast<CompositeCopy*>(self); auto* src=static_cast<const CompositeCopy*>(source);
    Copy_Construct_Pointer_Vector_JL(&v->Pointers,&src->Pointers);
    Initialize_Copy_Hash(&v->IntegerVectors,&src->IntegerVectors,0x30);
    Insert_Integer_Vector_Range_NN(&v->IntegerVectors,src->IntegerVectors.Head->Next,src->IntegerVectors.Head);
    new (&v->Path) LocomotorSubObject(src->Path);
    v->Triples={nullptr,nullptr,nullptr};
    if(src->Triples.First!=src->Triples.Last) {
        const auto count=src->Triples.Last-src->Triples.First;
        v->Triples.First=static_cast<CopyTriple*>(statics::Allocate_Record12_Storage(&v->Triples,static_cast<std::uint64_t>(count)));
        v->Triples.End=v->Triples.First+count;
        auto* out=v->Triples.First;
        for(auto* in=src->Triples.First;in!=src->Triples.Last;++in,++out) {out->Words[0]=in->Words[0];out->Words[1]=in->Words[1];out->Words[2]=in->Words[2];}
        v->Triples.Last=out;
    }
    v->FlagPairs={nullptr,nullptr,nullptr};
    if(src->FlagPairs.First!=src->FlagPairs.Last) {
        const auto count=src->FlagPairs.Last-src->FlagPairs.First;
        v->FlagPairs.First=static_cast<CopyTriple*>(statics::Allocate_Record12_Storage(&v->FlagPairs,static_cast<std::uint64_t>(count)));
        v->FlagPairs.Last=v->FlagPairs.First; v->FlagPairs.End=v->FlagPairs.First+count;
        auto* out=v->FlagPairs.First;
        for(auto* in=src->FlagPairs.First;in!=src->FlagPairs.Last;++in,++out) {
            out->Words[0]=in->Words[0];out->Words[1]=in->Words[1];
            *reinterpret_cast<std::uint8_t*>(&out->Words[2])=*reinterpret_cast<const std::uint8_t*>(&in->Words[2]);
        }
        v->FlagPairs.Last=out;
    }
    v->Words={nullptr,nullptr,nullptr};
    if(src->Words.First!=src->Words.Last) {
        const auto count=src->Words.Last-src->Words.First;
        v->Words.First=static_cast<std::uint32_t*>(Allocate_Count_Dwords_IY(&v->Words,static_cast<std::uint64_t>(count)));
        v->Words.Last=v->Words.First;v->Words.End=v->Words.First+count;
        auto* out=v->Words.First; std::memmove(out,src->Words.First,static_cast<std::size_t>(count)*4);v->Words.Last=out+count;
    }
    v->Records={nullptr,nullptr,nullptr};
    if(src->Records.First!=src->Records.Last) {
        const auto count=src->Records.Last-src->Records.First;
        v->Records.First=static_cast<CopyRecord68*>(statics::Allocate_Record104_Storage(&v->Records,static_cast<std::uint64_t>(count)));
        v->Records.Last=v->Records.First;v->Records.End=v->Records.First+count;
        auto* out=v->Records.First;
        for(auto* in=src->Records.First;in!=src->Records.Last;++in,++out) Copy_Record_64_JR(out,in);
        v->Records.Last=out;
    }
    Copy_Integer_Quad_Hash_PJ(&v->QuadHash100,&src->QuadHash100); Copy_Integer_Quad_Hash_PJ(&v->QuadHash140,&src->QuadHash140);
    Initialize_Copy_Hash(&v->ByteHash,&src->ByteHash,0x18);
    Insert_Signed_Byte_Range_MV(&v->ByteHash,src->ByteHash.Head->Next,src->ByteHash.Head);
    for(int i=0;i<4;++i) v->Values1c0[i]=src->Values1c0[i];
    for(int i=0;i<3;++i) v->Values200[i]=src->Values200[i];
    v->Empty1d0={nullptr,nullptr,nullptr}; v->Empty1e8={nullptr,nullptr,nullptr};
    v->Values200[3]=src->Values200[3];v->Value210=src->Value210;
    const auto value218=src->Value218;v->Element=nullptr;v->Value218=value218;
    v->Value228=src->Value228;v->Value22c=src->Value22c;v->Flag230=src->Flag230;
    for(int i=0;i<4;++i) v->Values234[i]=src->Values234[i];
    v->Value248=src->Value248;v->Value250=src->Value250;v->Value254=src->Value254;
    Copy_Oriented_Rect_BV(v->Rectangle,src->Rectangle);
    if(src->Element) {void* memory=reimpl::call<void*>(0x140769c58,std::uint64_t{0x70});v->Element=memory ? new(memory) LocomotorElement(*src->Element):nullptr;}
    return self;
}
REIMPL_REPLACE(0x14040d160,leaf::Copy_Composite_State_PV);
}
namespace leaf {
void Emit_Ribbon_Quads_PV(void* self,void*,const void* position) {const auto* ids=static_cast<const std::int32_t*>(position);engine::graphics::Emit_Terrain_Ribbon(self,ids[0],ids[1],ids[2],engine::graphics::Terrain_Ribbon_Debug()!=0);}
REIMPL_REPLACE(0x140159100,leaf::Emit_Ribbon_Quads_PV);
}
namespace leaf {
bool Update_Aiming_Bones_PV(void* self) {
    auto* b=static_cast<AimBehavior*>(self);auto* object=b->Object;auto* a=object->Aim;
    if(!a || a->YawBone==-1 || !object->Type) return false;
    auto* t=object->Type;const float step=t->Step;
    const float pi=(0x1.921fb6p+1f),two=(2.0f),circle=(360.0f);
    float target[3];std::memcpy(target,a->TargetPosition,12);
    if(!a->AimAtPosition) {
        float angles[3];Aim_Default(b,t,angles);
        if(Angles_Equal_Within_Tolerance_BZ(a->Angles,angles)) {a->Tracking=0;return false;}
        if(!a->Tracking) {
            std::memcpy(a->TargetAngles,a->Angles,12);a->Tracking=1;
            a->StartTime=static_cast<float>(static_cast<std::uint64_t>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()))/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
        }
    } else {
        float origin[3];std::memcpy(origin,object->Position,12);AimMatrix bone;
        if(alHModel_Copy_Matrix_NF(game::Get_Hierarchy_Model(object->Model),a->YawBone,&bone)) {
            origin[0]=bone.Rows[0][3];origin[1]=bone.Rows[1][3];origin[2]=bone.Rows[2][3];
        }
        // The original reserves 0x90 bytes for Direction_To_Euler's output.
        alignas(16) float direction[36];float angles[4];
        Direction_To_Euler_BV(direction,origin,target);
        Subtract_Euler_Once_CE(direction,angles,b->Object->Angles);
        float yaw=Wrap_Aim(angles[2]),pitch=Wrap_Aim(angles[1]);
        if(t->ProjectileCount>0) {
            auto* projectile=static_cast<ProjectileType*>(Entry_Value_At_Or_Null(t,b->Object->ProjectileIndex));
            if(projectile && projectile->LaunchMode==3) {
                std::memcpy(origin,b->Object->Position,12);float launch=0,speed=0;
                const auto selected=a->SelectedBone;
                if(selected>=0 && selected<a->BoneCount) {
                    const auto index=a->Bones[static_cast<std::int8_t>(selected)];
                    if(index>=0) {
                        alHModel_Copy_Matrix_NF(game::Get_Hierarchy_Model(b->Object->Model),index,&bone);
                        origin[0]=bone.Rows[0][3];origin[1]=bone.Rows[1][3];origin[2]=bone.Rows[2][3];
                    }
                }
                if(!Solve_Projectile_Launch_CG(projectile,origin,target,&launch,&speed)) return false;
                pitch=Wrap_Aim(-((circle/(pi*two))*launch));
            }
        }
        float limit=t->YawLimit;if(GameObject_Can_Move_OT(b->Object)) limit=t->MovingYawLimit;
        if(limit<static_cast<float>(foundation::Absolute(static_cast<double>(yaw)))) return false;
        if(!t->YawOnly) {
            limit=t->PitchLimit;if(GameObject_Can_Move_OT(b->Object)) limit=t->MovingPitchLimit;
            if(limit<static_cast<float>(foundation::Absolute(static_cast<double>(pitch)))) return false;
        }
        a->TargetAngles[1]=pitch;a->TargetAngles[0]=0;a->TargetAngles[2]=yaw;a->StartTime=0;a->Tracking=0;
    }
    if(!Angles_Equal_Within_Tolerance_BZ(a->TargetAngles,a->Angles)) {
        float angles[3];Aim_Default(b,t,angles);
        if(Angles_Equal_Within_Tolerance_BZ(a->TargetAngles,angles) && a->StartTime!=0) return false;
        const float desired=a->TargetAngles[1],current=a->Angles[1];
        float pitch=current;
        if(desired>current) pitch=Min_SS(desired,current+step);
        else if(current>desired) pitch=Max_SS(desired,current-step);
        a->Angles[1]=pitch;
        const float delta=Wrap_Aim(a->TargetAngles[2]-a->Angles[2]);
        if(delta!=0) a->Angles[2]=(delta>0 ? Min_SS(step,delta):Max_SS(-step,delta))+a->Angles[2];
        a->Angles[2]=Wrap_Aim(a->Angles[2]);
        float limit=t->YawLimit;if(GameObject_Can_Move_OT(b->Object)) limit=t->MovingYawLimit;
        float yaw=a->Angles[2];yaw=(-limit>yaw)?-limit:Min_SS(limit,yaw);a->Angles[2]=yaw;
        const float radians=((pi*two)/circle)*yaw;
        const auto exponent=std::bit_cast<std::uint32_t>(radians)&0x7f800000;
        AimMatrix matrix=Aim_Identity();
        const float sine=exponent>0x1d000000?foundation::Sine(radians):radians;
        const float cosine=exponent>0x1d000000?foundation::Cosine(radians):(1.0f);
        for(int row=0;row<3;++row) {
            const float x=matrix.Rows[row][0],y=matrix.Rows[row][1];
            matrix.Rows[row][0]=y*sine+x*cosine;matrix.Rows[row][1]=y*cosine-x*sine;
        }
        if(!t->YawOnly && a->PitchBone==-1) Rotate_Matrix_Y_BT(&matrix,((pi*two)/circle)*pitch);
        Store_Record_And_Set_Flag20(game::Get_Hierarchy_Model(b->Object->Model),a->YawBone,&matrix);
        if(a->PitchBone!=-1) {
            matrix=Aim_Identity();Rotate_Matrix_Y_BT(&matrix,((pi*two)/circle)*pitch);
            Store_Record_And_Set_Flag20(game::Get_Hierarchy_Model(b->Object->Model),a->PitchBone,&matrix);
        }
    }
    return true;
}
REIMPL_REPLACE(0x140631210,leaf::Update_Aiming_Bones_PV);
}
namespace leaf {
void Build_Graph_Components_PV(void*,void* graph,void* output) {
    auto* g=static_cast<CellGraph*>(graph);auto* out=static_cast<ComponentResult*>(output);
    std::uint32_t seed=0;
    while(seed<g->Count && g->Cells[seed].Visited) ++seed;
    if(seed>=g->Count) seed=0xffffffff;
    out->Count=0;auto* arena=out->ComponentArena;GraphComponent* components=nullptr;
    if(!arena->Locked) {arena->Locked=1;components=reinterpret_cast<GraphComponent*>(arena->Data)+arena->Used;}
    out->Components=components;
    std::uint32_t count=0;
    if(seed!=0xffffffff) {
        // Each cell is marked before it is pushed and can only enter the stack once.
        std::vector<std::uint32_t> stack(g->Count);
        do {
            std::uint32_t top=0;stack[top++]=seed;
            auto& start=g->Cells[seed];const auto type=start.Type;start.Visited=1;start.Component=count;
            if(!components || count>=arena->Capacity-arena->Used)throw std::length_error("Collision component arena exhausted");
            auto* cells=Acquire_Graph_List();Append_Graph_Id(cells,seed);
            std::uint32_t area=0;
            while(top) {
                const auto current=stack[--top];
                auto& cell=g->Cells[current];area+=cell.Height*cell.Width;
                auto* neighbors=g->Adjacency[current];const auto degree=neighbors[0];
                for(std::uint32_t j=0;j<degree;++j) {
                    const auto next=neighbors[j+1];auto& neighbor=g->Cells[next];
                    if(!neighbor.Visited && neighbor.Type==type) {
                        neighbor.Component=count;neighbor.Visited=1;stack[top++]=next;
                        Append_Graph_Id(cells,next);
                    }
                }
            }
            Commit_Graph_List(cells[0]);
            components[count].Type=type;components[count].Cells=cells;components[count].Flag=0;components[count].Area=area;
            ++count;
            if(seed<g->Count) while(g->Cells[seed].Visited) {++seed;if(seed>=g->Count) break;}
            else break;
        } while(seed<g->Count && seed!=0xffffffff);
    }
    arena=out->LinkArena;const auto used=arena->Used;
    if(used+count>arena->Capacity) out->Links=nullptr;
    else if(!arena->Locked) {
        arena->Used=used+count;out->Links=reinterpret_cast<std::uint32_t**>(arena->Data)+used;
        if(out->Links && out->ComponentArena->Locked) {
            auto* a=out->ComponentArena;
            if(a->Capacity-a->Used<count) a->Used=a->Capacity;
            else {a->Locked=0;a->Used+=count;out->Count=count;}
        }
    } else out->Links=nullptr;
    // IDs are dense. Tag each neighbor with the last source component that
    // emitted it, preserving first-encounter order without shared scratch state.
    std::vector<std::uint32_t> seen(out->Count,UINT32_MAX);
    for(std::uint32_t i=0;i<out->Count;++i) {
        auto* component=&out->Components[i];const auto degree=component->Cells[0];
        auto* links=Acquire_Graph_List();links[0]=0;std::uint32_t previous=0xffffffff;
        for(std::uint32_t j=0;j<degree;++j) {
            auto* list=component->Cells;const auto cell=(!list || j>=list[0])?0xffffffff:list[j+1];
            auto* adjacent=g->Adjacency[cell];const auto n=adjacent[0];
            for(std::uint32_t k=0;k<n;++k) {
                const auto id=g->Cells[adjacent[k+1]].Component;
                if(id!=i && id!=previous) {
                    previous=id;
                    if(seen.at(id)!=i) {
                        seen[id]=i;
                        Append_Graph_Id(links,id);
                    }
                }
            }
        }
        Commit_Graph_List(links[0]);out->Links[i]=links;
    }
}
REIMPL_REPLACE(0x14050d540,leaf::Build_Graph_Components_PV);
}
