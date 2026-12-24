#include "game/modes/land_search.hpp"
#include "game/modes/formation_order.hpp"
#include "game/foundation/math_runtime.hpp"
// Recovery group qc. Original names unknown; layouts follow the assigned disassembly.
#include "core/hook.hpp"
#include "game/leaf/leaf_qc/leaf_api_qc.hpp"
#include "game/leaf/leaf_qd/leaf_api_qd.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_px/leaf_api_px.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_pj/leaf_api_pj.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/collision/collision_common.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
// Effect enable bytes read by 140183990.
struct EffectFlags { std::uint8_t Gap[0x20]; std::uint8_t Primary,Secondary; };
FIELD(EffectFlags,Primary,0x20); FIELD(EffectFlags,Secondary,0x21);
// The maps use circular list nodes, with bucket first/last pointers.
struct Links { Links* Next; Links* Prev; };
FIELD(Links,Next,0); FIELD(Links,Prev,8); static_assert(sizeof(Links)==0x10);
struct Bucket { Links* First; Links* Last; };
FIELD(Bucket,First,0); FIELD(Bucket,Last,8); static_assert(sizeof(Bucket)==0x10);
struct HashMap { float Load0,Load4; Links* Head; std::uint64_t Size; Bucket* First; Bucket* Last; Bucket* End; std::uint64_t Mask,Count; };
FIELD(HashMap,Load0,0); FIELD(HashMap,Load4,4); FIELD(HashMap,Head,8); FIELD(HashMap,Size,0x10);
FIELD(HashMap,First,0x18); FIELD(HashMap,Last,0x20); FIELD(HashMap,End,0x28); FIELD(HashMap,Mask,0x30); FIELD(HashMap,Count,0x38);
static_assert(sizeof(HashMap)==0x40);
struct InsertResult { Links* Node; std::uint8_t Inserted; };
FIELD(InsertResult,Node,0); FIELD(InsertResult,Inserted,8);
struct Position { Links* Before; Links* Found; };
FIELD(Position,Before,0); FIELD(Position,Found,8); static_assert(sizeof(Position)==0x10);
// A tree sentinel allocated by 1404961c0; the flags word is color/isnil.
struct TreeHead { void* Left; void* Parent; void* Right; std::uint16_t Flags; std::uint8_t Gap[0x26]; };
FIELD(TreeHead,Left,0); FIELD(TreeHead,Parent,8); FIELD(TreeHead,Right,0x10); FIELD(TreeHead,Flags,0x18); static_assert(sizeof(TreeHead)==0x40);
struct TreeValue { TreeHead* Head; std::uint64_t Size,Extra; std::uint16_t Flags; std::uint8_t Gap[6]; };
FIELD(TreeValue,Head,0); FIELD(TreeValue,Size,8); FIELD(TreeValue,Extra,0x10); FIELD(TreeValue,Flags,0x18);
struct QwordNode { Links Link; std::uint64_t Key; TreeValue Value; };
FIELD(QwordNode,Link,0); FIELD(QwordNode,Key,0x10); FIELD(QwordNode,Value,0x18); static_assert(sizeof(QwordNode)==0x38);
// Object identity at +50, as read by both object-task hash insertions.
struct IdObject { std::uint8_t Gap[0x50]; std::int32_t Id; }; FIELD(IdObject,Id,0x50);
struct Tasks { void* First; void* Last; void* End; std::uint64_t Extra; };
FIELD(Tasks,First,0); FIELD(Tasks,Last,8); FIELD(Tasks,End,0x10); FIELD(Tasks,Extra,0x18); static_assert(sizeof(Tasks)==0x20);
struct TaskValue { IdObject* Key; Tasks Value; };
FIELD(TaskValue,Key,0); FIELD(TaskValue,Value,8);
struct TaskNode { Links Link; TaskValue Pair; };
FIELD(TaskNode,Link,0); FIELD(TaskNode,Pair,0x10); static_assert(sizeof(TaskNode)==0x38);
struct Composite { std::uint64_t Key; game_stl::String Name; std::uint8_t Value; };
FIELD(Composite,Key,0); FIELD(Composite,Name,8); FIELD(Composite,Value,0x28);
struct CompositeNode { Links Link; Composite Pair; };
FIELD(CompositeNode,Link,0); FIELD(CompositeNode,Pair,0x10); static_assert(sizeof(CompositeNode)==0x40);
struct NameNode { Links Link; game_stl::String Key; HashMap Value; };
FIELD(NameNode,Link,0); FIELD(NameNode,Key,0x10); FIELD(NameNode,Value,0x30); static_assert(sizeof(NameNode)==0x70);
float Count_Float(std::uint64_t value) {
    if(!(value>>63)) return static_cast<float>(static_cast<std::int64_t>(value));
    const float half=static_cast<float>(static_cast<std::int64_t>((value>>1)|(value&1)));
    return half+half;
}
[[noreturn]] void Hash_Too_Long() {
    reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x140800768));
    __assume(0);
}
void Set_Result(void* out,Links* node,bool inserted) {
    auto* result=static_cast<InsertResult*>(out); result->Node=node; result->Inserted=static_cast<std::uint8_t>(inserted);
}
// List splice and the three distinct bucket-end cases, in native store order.
void Link_Node(HashMap* map,Links* node,Links* before,std::uint64_t hash,std::uint64_t oldSize) {
    Links* prev=before->Prev;
    map->Size=oldSize+1; node->Next=before; node->Prev=prev; prev->Next=node; before->Prev=node;
    auto& bucket=map->First[hash&map->Mask];
    if(bucket.First==map->Head) { bucket.First=node; bucket.Last=node; }
    else if(bucket.First==before) bucket.First=node;
    else if(bucket.Last==prev) bucket.Last=node;
}
Position Find_Object_Position(HashMap* map,std::uint64_t hash,std::int32_t id) {
    const auto& bucket=map->First[hash&map->Mask];
    Links* node=bucket.Last;
    if(node==map->Head) return {map->Head,nullptr};
    while(id<reinterpret_cast<TaskNode*>(node)->Pair.Key->Id) {
        if(node==bucket.First) return {node,nullptr};
        node=node->Prev;
    }
    return {node->Next,reinterpret_cast<TaskNode*>(node)->Pair.Key->Id>=id ? node : nullptr};
}
std::uint64_t Composite_Hash(const Composite* value) {
    const auto* data=reinterpret_cast<const std::uint8_t*>(value->Name.c_str());
    std::uint64_t hash=0xcbf29ce484222325ULL;
    const auto size=value->Name.Size;
    for(std::uint64_t i=0;i<size;++i) hash=(hash^data[i])*0x100000001b3ULL;
    return (value->Key^0xdeadbeefULL)+hash;
}
void* Insert_Tasks(void* self,void* out,void* value,bool move) {
    auto* map=static_cast<HashMap*>(self); auto* source=static_cast<TaskValue*>(value);
    const auto hash=static_cast<std::uint64_t>(static_cast<std::int64_t>(source->Key->Id))^0xdeadbeefULL;
    auto position=Find_Object_Position(map,hash,source->Key->Id);
    if(position.Found) { Set_Result(out,position.Found,false); return out; }
    if(map->Size==0x492492492492492ULL) Hash_Too_Long();
    auto* node=static_cast<TaskNode*>(game_stl::Game_New(0x38)); node->Pair.Key=source->Key;
    if(move) {
        void* end=source->Value.End; void* first=source->Value.First; void* last=source->Value.Last;
        source->Value.End=nullptr; source->Value.Last=nullptr; source->Value.First=nullptr;
        node->Pair.Value.First=first; node->Pair.Value.Last=last; node->Pair.Value.End=end; node->Pair.Value.Extra=source->Value.Extra;
    } else leaf::Copy_Build_Task_Vector_MP(&node->Pair.Value,&source->Value);
    auto size=map->Size;
    if(Count_Float(size+1)/Count_Float(map->Count)>map->Load0) {
        leaf::Grow_Object_Id_Hash_QB(map); position=Find_Object_Position(map,hash,node->Pair.Key->Id); size=map->Size;
    }
    Link_Node(map,&node->Link,position.Before,hash,size); Set_Result(out,&node->Link,true); return out;
}
void* Insert_Composite(void* self,void* out,void* value,bool move) {
    auto* map=static_cast<HashMap*>(self); auto* source=static_cast<Composite*>(value); const auto hash=Composite_Hash(source);
    Position position; leaf::Find_Composite_Bucket_Position_KS(map,&position,source,hash);
    if(position.Found) { Set_Result(out,position.Found,false); return out; }
    if(map->Size==0x3ffffffffffffffULL) Hash_Too_Long();
    auto* node=static_cast<CompositeNode*>(game_stl::Game_New(0x40)); node->Pair.Key=source->Key;
    game_stl::Construct_Empty(&node->Pair.Name);
    try {
    if(move) {
        node->Pair.Name.Pointer=nullptr; node->Pair.Name.Size=0; node->Pair.Name.Capacity=0;
        std::memcpy(&node->Pair.Name,&source->Name,16);
        std::memcpy(&node->Pair.Name.Size,&source->Name.Size,16);
        source->Name.Size=0; source->Name.Capacity=15; source->Name.Buffer[0]=0; node->Pair.Value=0;
    } else {
        leaf::Copy_String_Construct(&node->Pair.Name,&source->Name); node->Pair.Value=source->Value;
    }
    auto size=map->Size;
    if(Count_Float(size+1)/Count_Float(map->Count)>map->Load4) {
        leaf::Grow_Composite_Hash_QB(map);
        auto* result=static_cast<Position*>(leaf::Find_Composite_Bucket_Position_KS(map,&position,&node->Pair,hash));
        position=*result; size=map->Size;
    }
    Link_Node(map,&node->Link,position.Before,hash,size); Set_Result(out,&node->Link,true); return out;
    }catch(...){game_stl::Tidy(&node->Pair.Name);game_stl::Game_Delete(node,0x40);throw;}
}
// Collision object and path fields used by 14067c1a0. Bounds are eight floats.
struct PathRecord { float X,Y; std::uint8_t Gap[0x2c]; };
FIELD(PathRecord,X,0); FIELD(PathRecord,Y,4); static_assert(sizeof(PathRecord)==0x34);
struct Motion { std::uint8_t Gap[0x200]; game_stl::Vector<PathRecord> Path; }; FIELD(Motion,Path,0x200);
struct MovingObject { std::uint8_t Gap[0x78]; float X,Y; std::uint8_t Gap80[4]; float Angles[3]; std::uint8_t Gap90[0x18]; Motion* Movement; };
FIELD(MovingObject,X,0x78); FIELD(MovingObject,Y,0x7c); FIELD(MovingObject,Angles,0x84); FIELD(MovingObject,Movement,0xa8);
struct Bounds { float Values[8]; }; static_assert(sizeof(Bounds)==0x20);
struct PointDirection { float X,Y,DX,DY; };
FIELD(PointDirection,X,0); FIELD(PointDirection,Y,4); FIELD(PointDirection,DX,8); FIELD(PointDirection,DY,0xc); static_assert(sizeof(PointDirection)==0x10);
float Root(float value) { return foundation::Square_Root(value); }
// Both COMISS/JBE and COMISD/JBE reject unordered normalization lengths.
void Normalize(float& x,float& y) { const float length=Root(y*y+x*x); if(static_cast<double>(length)>0.0) { const float inverse=1.0f/length; x=x*inverse; y=y*inverse; } }
float Boundary_Distance(const PointDirection& line,float dx,float dy,float x,float y,float best,bool final) {
    if(!(0.0f>line.DY*dy+line.DX*dx)) return best;
    float nx=dx,ny=dy; Normalize(nx,ny);
    const float perpendicular=-line.DY;
    const float dot=line.DX*ny+nx*perpendicular;
    const float absolute=static_cast<float>(foundation::Absolute(static_cast<double>(dot)));
    if(absolute==1.0f) return best;
    const float divisor=nx*line.DX-ny*perpendicular;
    if(divisor==0.0f) return best;
    const float factor=((line.X-x)*ny-(line.Y-y)*nx)/divisor;
    const float ix=line.X+perpendicular*factor,iy=line.Y+line.DX*factor;
    const float ex=x-ix,ey=y-iy;
    const float distance=Root(final ? ex*ex+ey*ey : ey*ey+ex*ex);
    // JB rejects unordered/negative; MINSS selects its second operand on NaN/equality.
    if(!(distance>=0.0f)) return best;
    return distance<best ? distance : best;
}
// Save-record fields, including the embedded identity at +10 and type name at type+10.
struct NamedType { std::uint8_t Gap[0x10]; game_stl::String Name; }; FIELD(NamedType,Name,0x10);
struct SaveRecord { std::uint8_t Gap[0x10]; std::uint8_t Identity[0x38]; NamedType* Type; std::uint32_t Field50,Field54; std::uint64_t Field58,Field60; void* Nested; std::uint32_t Field70,Field74,Field78,Field7c; std::uint64_t Field80; };
FIELD(SaveRecord,Identity,0x10); FIELD(SaveRecord,Type,0x48); FIELD(SaveRecord,Field50,0x50); FIELD(SaveRecord,Field54,0x54);
FIELD(SaveRecord,Field58,0x58); FIELD(SaveRecord,Field60,0x60); FIELD(SaveRecord,Nested,0x68); FIELD(SaveRecord,Field70,0x70);
FIELD(SaveRecord,Field74,0x74); FIELD(SaveRecord,Field78,0x78); FIELD(SaveRecord,Field7c,0x7c); FIELD(SaveRecord,Field80,0x80);
#undef FIELD
}

namespace leaf {
bool Compare_Selection_Distance_QC(void* first,void* second) {
    if(!first || !second) return false;
    float a[4]={},b[4]={}; Nearest_Eligible_To_Centroid_PZ(first,a); Nearest_Eligible_To_Centroid_PZ(second,b);
    const auto& center=engine::modes::Formation_Order::Current->Average;
    const float ax=a[0]-center.X,ay=a[1]-center.Y,az=a[2]-center.Z;
    const float av=Root((ax*ax+ay*ay)+az*az);
    const float bx=b[0]-center.X,by=b[1]-center.Y,bz=b[2]-center.Z;
    return Root((bx*bx+by*by)+bz*bz)>=av;
}
REIMPL_REPLACE(0x14043b320,leaf::Compare_Selection_Distance_QC);
void* Insert_Qword_Tree_QC(void* self,void* out,const void* key) {
    auto* map=static_cast<HashMap*>(self); const auto* bytes=static_cast<const std::uint8_t*>(key);
    std::uint64_t hash=0xcbf29ce484222325ULL;
    for(unsigned i=0;i<8;++i) hash=(hash^bytes[i])*0x100000001b3ULL;
    auto& bucket=map->First[hash&map->Mask]; Links* before=map->Head; Links* candidate=bucket.Last;
    if(candidate!=before) {
        for(;;) {
            if(*static_cast<const std::uint64_t*>(key)==reinterpret_cast<QwordNode*>(candidate)->Key) { Set_Result(out,candidate,false); return out; }
            if(candidate==bucket.First) break;
            candidate=candidate->Prev;
        }
        before=candidate;
    }
    if(map->Size==0x492492492492492ULL) Hash_Too_Long();
    auto* node=static_cast<QwordNode*>(game_stl::Game_New(0x38)); node->Key=*static_cast<const std::uint64_t*>(key);
    node->Value.Head=nullptr; node->Value.Size=0;
    auto* head=static_cast<TreeHead*>(game_stl::Game_New(0x40)); head->Left=head; head->Parent=head; head->Right=head; head->Flags=0x101;
    node->Value.Head=head; node->Value.Extra=0; node->Value.Flags=0;
    auto size=map->Size;
    if(Count_Float(size+1)/Count_Float(map->Count)>map->Load0) {
        Grow_Qword_Hash_QB(map); const auto& fresh=map->First[hash&map->Mask]; candidate=fresh.Last; before=map->Head;
        if(candidate!=map->Head) {
            while(node->Key!=reinterpret_cast<QwordNode*>(candidate)->Key) { if(candidate==fresh.First) break; candidate=candidate->Prev; }
            before=node->Key==reinterpret_cast<QwordNode*>(candidate)->Key ? candidate->Next : candidate;
        }
        size=map->Size;
    }
    Link_Node(map,&node->Link,before,hash,size); Set_Result(out,&node->Link,true); return out;
}
REIMPL_REPLACE(0x1404961c0,leaf::Insert_Qword_Tree_QC);
void* Insert_Object_Tasks_Copy_QC(void* self,void* out,void* value) { return Insert_Tasks(self,out,value,false); }
REIMPL_REPLACE(0x1404d19e0,leaf::Insert_Object_Tasks_Copy_QC);
void* Insert_Object_Tasks_Move_QC(void* self,void* out,void* value) { return Insert_Tasks(self,out,value,true); }
REIMPL_REPLACE(0x1404d1eb0,leaf::Insert_Object_Tasks_Move_QC);
void* Insert_Composite_Move_QC(void* self,void* out,void* value) { return Insert_Composite(self,out,value,true); }
REIMPL_REPLACE(0x1404da590,leaf::Insert_Composite_Move_QC);
void* Insert_Composite_Copy_QC(void* self,void* out,const void* value) { return Insert_Composite(self,out,const_cast<void*>(value),false); }
REIMPL_REPLACE(0x1404da7a0,leaf::Insert_Composite_Copy_QC);
void* Copy_Name_Nested_Hash_QC(void* self,const void* source) {
    auto* map=static_cast<HashMap*>(self); const auto* src=static_cast<const HashMap*>(source);
    std::memcpy(&map->Load0,&src->Load0,8); map->Head=nullptr; map->Size=0;
    auto* head=static_cast<Links*>(game_stl::Game_New(0x70)); head->Next=head; head->Prev=head; map->Head=head;
    map->First=nullptr; map->Last=nullptr; map->End=nullptr; map->Mask=src->Mask; map->Count=src->Count;
    const auto entries=static_cast<std::uint64_t>((reinterpret_cast<std::intptr_t>(src->Last)-reinterpret_cast<std::intptr_t>(src->First))>>3);
    Assign_Qword_Storage_KO(&map->First,entries,reinterpret_cast<std::uint64_t>(head));
    const Links* sourceHead=src->Head;
    for(const Links* link=sourceHead->Next;link!=sourceHead;link=link->Next) {
        const auto* entry=reinterpret_cast<const NameNode*>(link);
        const auto hash=static_cast<std::uint64_t>(reimpl::original<std::int64_t(*)(std::uint64_t,const std::string*)>(0x14011f9c0)(reinterpret_cast<std::uint64_t>(map),reinterpret_cast<const std::string*>(&entry->Key)));
        Position position; Find_String_Bucket_Range_KZ_Entry(map,&position,&entry->Key,hash);
        if(position.Found) continue;
        if(map->Size==0x249249249249249ULL) Hash_Too_Long();
        auto* node=static_cast<NameNode*>(game_stl::Game_New(0x70)); Copy_String_Construct(&node->Key,&entry->Key); Copy_Signed_Qword_Hash_PJ(&node->Value,&entry->Value);
        auto size=map->Size;
        if(Count_Float(size+1)/Count_Float(map->Count)>map->Load4) {
            Grow_Name_Hash_QB(map); Position fresh;
            auto* result=static_cast<Position*>(Find_String_Bucket_Range_KZ_Entry(map,&fresh,&node->Key,hash)); position=*result; size=map->Size;
        }
        Link_Node(map,&node->Link,position.Before,hash,size);
    }
    return self;
}
REIMPL_REPLACE(0x1404e0b50,leaf::Copy_Name_Nested_Hash_QC);
bool Project_To_Collision_Boundary_QC(void* object,void* peer,float* output) {
    if(!object || !peer) return false;
    engine::pathfinding::Land_Search search;
    search.Query.Object=object;
    Bounds bounds; collision::Initialize_Collision_Bounds(&bounds);
    std::uint32_t kind;
    if(!Build_Collision_Path_Bounds_PX(peer,bounds.Values,&kind)) return false;
    auto* moving=static_cast<MovingObject*>(object); auto* motion=moving->Movement; if(!motion) return false;
    float direction[2]; Degrees_To_Cos_Sin_LB_Entry(moving->Angles,direction);
    float dx=direction[0],dy=direction[1]; Normalize(dx,dy);
    const auto count=static_cast<std::uint32_t>((reinterpret_cast<std::intptr_t>(motion->Path.Last)-reinterpret_cast<std::intptr_t>(motion->Path.First))/0x34);
    if(count>=2) {
        auto* first=static_cast<PathRecord*>(Get_Entry_Clamped(&motion->Path,0)); auto* second=static_cast<PathRecord*>(Get_Entry_Clamped(&motion->Path,1));
        float px=second->X-first->X,py=second->Y-first->Y; Normalize(px,py);
        if(px*px+py*py>0.0f) { dx=px; dy=py; }
    }
    const float y=moving->Y,x=moving->X;
    float best=3.402823466e+38f; // 0x140819830, FLT_MAX
    PointDirection line;
    using LineFn=PointDirection*(*)(const void*,PointDirection*);
    reimpl::original<LineFn>(0x14020d540)(&bounds,&line);
    best=Boundary_Distance(line,dx,dy,x,y,best,false);
    PointDirection temporary;
    line=*reimpl::original<LineFn>(0x14020d5f0)(&bounds,&temporary);
    best=Boundary_Distance(line,dx,dy,x,y,best,false);
    line=*reimpl::original<LineFn>(0x14020d3f0)(&bounds,&temporary);
    best=Boundary_Distance(line,dx,dy,x,y,best,false);
    line=*reimpl::original<LineFn>(0x14020d4a0)(&bounds,&temporary);
    best=Boundary_Distance(line,dx,dy,x,y,best,true);
    output[2]=0.0f; output[1]=dy*best+y; output[0]=x+dx*best; return true;
}
REIMPL_REPLACE(0x14067c1a0,leaf::Project_To_Collision_Boundary_QC);
std::uint32_t Save_Object_Record_QC(void* self,ChunkWriterClass* writer) {
    auto* record=static_cast<SaveRecord*>(self); writer->Begin_Chunk(0xb);
    void* identity=self;
    std::uint8_t ok=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0))&1;
    ok&=static_cast<std::uint8_t>(writer->Write(&identity,8,nullptr)); ok&=static_cast<std::uint8_t>(writer->End_Micro_Chunk()); foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    ok&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(1)); game_stl::String name; Copy_String_Construct(&name,&record->Type->Name);
    ok&=static_cast<std::uint8_t>(writer->Write_String(name.c_str(),nullptr));
    // The original destroys only heap storage; its dead temporary is not reset.
    if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
    ok&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    const auto field=[&](std::uint8_t id,const void* value,std::int32_t size) { ok&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(id)); ok&=static_cast<std::uint8_t>(writer->Write(value,size,nullptr)); ok&=static_cast<std::uint8_t>(writer->End_Micro_Chunk()); };
    field(2,&record->Field50,4); field(3,&record->Field54,4); field(4,&record->Field58,8);
    if(record->Field60) { ok&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(5)); std::uint8_t part=static_cast<std::uint8_t>(writer->Write(&record->Field60,8,nullptr))&1; part&=static_cast<std::uint8_t>(writer->End_Micro_Chunk()); ok&=part; }
    field(6,&record->Field70,4); field(7,&record->Field74,4); field(8,&record->Field80,8); field(9,&record->Field78,4); field(10,&record->Field7c,4);
    identity=&record->Identity; field(13,&identity,8); foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity)); writer->End_Chunk();
    if(record->Nested) { ok &= writer->Begin_Chunk(12); ok &= Save_Object_State_PZ(record->Nested,writer); ok &= writer->End_Chunk(); }
    return ok;
}
REIMPL_REPLACE(0x140693200,leaf::Save_Object_Record_QC);
}
