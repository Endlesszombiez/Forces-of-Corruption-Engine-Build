#include "game/ai/player_restore.hpp"
#include <cstdio>
#include "game/gameobject/behavior_queries.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#include "game/gameobject/movement_layer.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/lua/script/type_wrapper.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/events/receive.hpp"
#include "game/events/queue.hpp"
#include "game/console/resources.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/text/font_manager.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/device_cache.hpp"
#include "game/render/transform_state.hpp"
#include "game/render/device_state.hpp"
#include "game/xml/document.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/connection_manager.hpp"
#include "game/net/connection.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
// Indirect-call recovery qn. Descriptive names are original-name unknown.
#include "game/players/registry_access.hpp"
#include "game/events/event_wire.hpp"
#include "leaf_api_qn.hpp"
#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/collision/collision_common.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/net/bit_stream.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include "game/leaf/leaf_no/leaf_api_no.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include <d3d9.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

namespace {
using Word=std::uintptr_t;
template<class F> F Slot(void* object,std::size_t index) { return (*static_cast<F**>(object))[index]; }
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)

// TheConsole: constructor 14007dca0; DrawText children created by 14007ec00,
// FillRect by 14007d100, ConsoleCommand children added by 14007d950.
struct Console {
    std::uint8_t Active; std::uint8_t Pad01[7]; void* Font;
    std::uint8_t Pad10[0x20]; game_stl::Vector<void*> Commands;
    std::uint8_t Pad48[0x58]; game_stl::Vector<void*> Texts;
    std::uint8_t PadB8[8]; void* Background;
};
FIELD(Console,Active,0); FIELD(Console,Font,8); FIELD(Console,Commands,0x30);
FIELD(Console,Texts,0xa0); FIELD(Console,Background,0xc0);
std::int32_t Text_Count(Console* s) { return static_cast<std::int32_t>(s->Texts.Last-s->Texts.First); }

// Camera state copied by 140140510, global base 140a6eb60.
struct CameraState {
    std::uint8_t Dirty0,Pad01,Dirty2,Pad03[2],Dirty5[5]; std::uint8_t Pad0A[2];
    std::uint8_t Pad0C[0x0c]; float EyeX; std::uint8_t Pad1C[0x0c]; float EyeY;
    std::uint8_t Pad2C[0x0c]; float EyeZ,Near,Far,NearScale; std::uint8_t Pad48[8];
    std::int32_t Projection; float Fov,Aspect,Left,Right,Bottom,Top;
    std::uint8_t Clip; std::uint8_t Pad6D[0x23]; float Basis[12];
};
FIELD(CameraState,Dirty0,0); FIELD(CameraState,Dirty2,2); FIELD(CameraState,Dirty5,5);
FIELD(CameraState,EyeX,0x18); FIELD(CameraState,EyeY,0x28); FIELD(CameraState,EyeZ,0x38);
FIELD(CameraState,Near,0x3c); FIELD(CameraState,Far,0x40); FIELD(CameraState,NearScale,0x44);
FIELD(CameraState,Projection,0x50); FIELD(CameraState,Fov,0x54); FIELD(CameraState,Aspect,0x58);
FIELD(CameraState,Left,0x5c); FIELD(CameraState,Right,0x60); FIELD(CameraState,Bottom,0x64);
FIELD(CameraState,Top,0x68); FIELD(CameraState,Clip,0x6c); FIELD(CameraState,Basis,0x90);
struct CameraViewport { std::uint8_t Pad[0x74]; float Left,Top,Right,Bottom; };
FIELD(CameraViewport,Left,0x74); FIELD(CameraViewport,Top,0x78); FIELD(CameraViewport,Right,0x7c); FIELD(CameraViewport,Bottom,0x80);

// MSVC unordered maps: the two iterator endpoints of each bucket refer to
// the same sentinel list. Layout is read by 1404e37b0 and 14064e3f0.
struct Link { Link* Next; Link* Prev; };
struct Bucket { Link* First; Link* Last; };
struct Table {
    std::uint8_t Traits; std::uint8_t TraitsPadding[3]; float MaxLoad; Link* Head; std::uint64_t Count;
    game_stl::Vector<Bucket> Buckets; std::uint64_t Mask,BucketCount;
};
FIELD(Link,Next,0); FIELD(Link,Prev,8); FIELD(Bucket,First,0); FIELD(Bucket,Last,8);
FIELD(Table,Traits,0); FIELD(Table,MaxLoad,4); FIELD(Table,Head,8); FIELD(Table,Count,0x10);
FIELD(Table,Buckets,0x18); FIELD(Table,Mask,0x30); FIELD(Table,BucketCount,0x38); static_assert(sizeof(Table)==0x40);
struct Position { Link* Before; Link* Found; };
struct IntegerValue { std::int32_t Key; std::uint32_t Pad; Word Value; };
struct IntegerNode { Link Links; IntegerValue Value; };
FIELD(Position,Before,0); FIELD(Position,Found,8); static_assert(sizeof(Position)==0x10);
FIELD(IntegerValue,Key,0); FIELD(IntegerValue,Value,8); FIELD(IntegerNode,Value,0x10);
struct NameNode { Link Links; game_stl::String Name; Table Values; };
FIELD(NameNode,Name,0x10); FIELD(NameNode,Values,0x30); static_assert(sizeof(NameNode)==0x70);
struct NamedValues { game_stl::String Name; Table Values; };
FIELD(NamedValues,Name,0); FIELD(NamedValues,Values,0x20);
struct ReferenceOwner { std::uint8_t Pad[0x40]; Table References; };
FIELD(ReferenceOwner,References,0x40);
std::uint64_t Integer_Hash(std::uint32_t key) {
    const auto bits=(key^0xdeadbeefu)&0x7fffffffu;
    const auto mixed=(bits%127773u)*16807u-(bits/127773u)*2836u;
    const auto positive=static_cast<std::int32_t>(mixed)<0?mixed+0x7fffffffu:mixed;
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(positive)));
}
float To_Float(std::uint64_t n) {
    if(n<0x8000000000000000ull) return static_cast<float>(static_cast<std::int64_t>(n));
    const auto half=static_cast<float>(static_cast<std::int64_t>((n>>1)|(n&1))); return half+half;
}
void Initialize_Table(Table& t) {
    t.Traits=0; t.MaxLoad=1.0f; t.Head=nullptr; t.Count=0;
    t.Head=static_cast<Link*>(game_stl::Game_New(0x20)); t.Head->Next=t.Head; t.Head->Prev=t.Head;
    t.Buckets={nullptr,nullptr,nullptr}; t.Mask=7; t.BucketCount=8;
    leaf::Assign_Qword_Storage_KO(&t.Buckets,16,reinterpret_cast<Word>(t.Head));
}
void Destroy_Table(Table& t) { foundation::Destroy_Trivial_Hash_Map32(&t); }
void Free_String(game_stl::String& s) { if(s.Capacity>=16) game_stl::Deallocate_Bytes(s.Pointer,s.Capacity+1); }

// GalacticPerceptionSystemClass +d0 holds PlanetAITargetLocationClass objects:
// 1404e2060 obtains them from 140665530, which writes vtable 1408b4780.
struct Perception { std::uint8_t Pad[0xd0]; void** First; void** Last; void** End; std::uint32_t FirstId,SecondId; };
FIELD(Perception,First,0xd0); FIELD(Perception,Last,0xd8); FIELD(Perception,End,0xe0);
FIELD(Perception,FirstId,0xe8); FIELD(Perception,SecondId,0xec);
// GameObjectTypeWrapper; load slot 15 reads GameObjectTypeClass pointer +28.
struct TypeWrapper { std::uint8_t Pad[0x28]; void* Type; void* Context; };
FIELD(TypeWrapper,Type,0x28); FIELD(TypeWrapper,Context,0x30);
struct DeferredReference { void* Type; void* Context; void* Wrapper; };
FIELD(DeferredReference,Type,0); FIELD(DeferredReference,Context,8); FIELD(DeferredReference,Wrapper,0x10); static_assert(sizeof(DeferredReference)==0x18);

// GameObjectClass subset used by 140683260, constructor 140388720.
struct MovementBehavior { std::uint8_t Pad[0x28c]; std::uint8_t Disabled; };
FIELD(MovementBehavior,Disabled,0x28c);
struct ObjectType { std::uint8_t Pad[0x169c]; std::int32_t MovementKind; };
FIELD(ObjectType,MovementKind,0x169c);
struct MovingObject {
    std::uint8_t Pad00[0x78]; float Position[3]; std::uint8_t Pad84[0x24]; MovementBehavior* Behavior;
    std::uint8_t PadB0[0x1e8]; ObjectType* Type; std::uint8_t Pad2A0[0x100]; std::uint8_t Flags;
};
FIELD(MovingObject,Position,0x78); FIELD(MovingObject,Behavior,0xa8); FIELD(MovingObject,Type,0x298); FIELD(MovingObject,Flags,0x3a0);

struct ModeState { std::uint8_t Pad[0x98]; std::uint8_t Enabled; };
FIELD(ModeState,Enabled,0x98);

// ObjectManager lists are ReferenceListClass<GameObjectClass> (0x48).
// TreeCullClass (vtable 140852548), constructor 14020e370 writes each of
// the four culling fields in the manager initializer in chunk_00069.c.
struct ReferenceList { std::uint8_t Storage[0x48]; };
static_assert(sizeof(ReferenceList)==0x48);
struct CullTree { void* VTable; std::uint8_t Pad08[0x30]; };
FIELD(CullTree,VTable,0); static_assert(sizeof(CullTree)==0x38);
struct DynamicPointers { void* VTable; void** Data; std::int32_t Count; std::uint32_t CapacityFlags; };
FIELD(DynamicPointers,VTable,0); FIELD(DynamicPointers,Data,8); FIELD(DynamicPointers,Count,0x10); FIELD(DynamicPointers,CapacityFlags,0x14);
struct ObjectManager {
    std::uint8_t Pad00[0x38]; ReferenceList All; Table ById; std::uint8_t PadC0[8]; ReferenceList* ByPlayer;
    CullTree* PlayerCull; CullTree* AllCull; CullTree* SpecialCull;
    std::uint8_t PadE8[0x128]; ReferenceList PositiveRange,Flag52,Marker334,PositiveAbility,Marker368,Marker397;
    DynamicPointers Marker35E,Flag2; std::uint8_t Pad3F0[0x18]; ReferenceList Marker37C;
    std::uint8_t Pad450[0xf8]; ReferenceList* Combat; void* Unused550; CullTree* SpaceCull;
    ReferenceList Marker335,Flag13; std::uint8_t Pad5F0[0x30]; std::uint32_t NextId;
    std::uint8_t Pad624[0x1a]; std::uint8_t RetainId;
};
FIELD(ObjectManager,All,0x38); FIELD(ObjectManager,ById,0x80); FIELD(ObjectManager,ByPlayer,0xc8);
FIELD(ObjectManager,PlayerCull,0xd0); FIELD(ObjectManager,AllCull,0xd8); FIELD(ObjectManager,SpecialCull,0xe0);
FIELD(ObjectManager,PositiveRange,0x210); FIELD(ObjectManager,Flag52,0x258); FIELD(ObjectManager,Marker334,0x2a0);
FIELD(ObjectManager,PositiveAbility,0x2e8); FIELD(ObjectManager,Marker368,0x330); FIELD(ObjectManager,Marker397,0x378);
FIELD(ObjectManager,Marker35E,0x3c0); FIELD(ObjectManager,Flag2,0x3d8); FIELD(ObjectManager,Marker37C,0x408);
FIELD(ObjectManager,Combat,0x548); FIELD(ObjectManager,SpaceCull,0x558); FIELD(ObjectManager,Marker335,0x560);
FIELD(ObjectManager,Flag13,0x5a8); FIELD(ObjectManager,NextId,0x620); FIELD(ObjectManager,RetainId,0x63e);
struct ListObjectType {
    std::uint8_t Pad00[0x13]; std::uint8_t Flag13; std::uint8_t Pad14[0x2d]; std::uint8_t Cull41,Cull42;
    std::uint8_t Pad43[0xf]; std::uint8_t Flag52,Pad53,Cull54,Pad55,Cull56,Cull57;
    std::uint8_t Pad58[0x5f4]; float Range;
    std::uint8_t Pad650[0x310]; std::int32_t Kind960; std::uint8_t Pad964[0x1c]; std::int32_t Kind980;
    std::uint8_t Pad984[0x1474]; float Ability1; std::uint8_t Pad1DFC[0x24]; float Ability2;
    std::uint8_t Pad1E24[0x3d0]; float Ability3;
};
FIELD(ListObjectType,Flag13,0x13); FIELD(ListObjectType,Cull41,0x41); FIELD(ListObjectType,Cull42,0x42);
FIELD(ListObjectType,Flag52,0x52); FIELD(ListObjectType,Cull54,0x54); FIELD(ListObjectType,Cull56,0x56); FIELD(ListObjectType,Cull57,0x57);
FIELD(ListObjectType,Range,0x64c); FIELD(ListObjectType,Kind960,0x960); FIELD(ListObjectType,Kind980,0x980);
FIELD(ListObjectType,Ability1,0x1df8); FIELD(ListObjectType,Ability2,0x1e20); FIELD(ListObjectType,Ability3,0x21f4);
struct CombatData { std::uint8_t Pad[0x198]; float Value; };
FIELD(CombatData,Value,0x198);
struct ListObject {
    void* VTable; std::uint8_t Pad08[0x10]; std::uint8_t Membership[0x10]; std::uint8_t CullObject[0x10];
    std::uint8_t Pad38[0x18]; std::uint32_t Id; std::uint8_t Pad54[4]; std::int32_t PlayerId;
    std::uint8_t Pad5C[0x94]; CombatData* Combat;
    std::uint8_t PadF8[0x1a0]; ListObjectType* Type; std::uint8_t Pad2A0[0x18]; void* Mode;
    std::uint8_t Pad2C0[0x74]; std::uint8_t Marker334,Marker335; std::uint8_t Pad336[0x28]; std::uint8_t Marker35E;
    std::uint8_t Pad35F[9]; std::uint8_t Marker368; std::uint8_t Pad369[0x13]; std::uint8_t Marker37C;
    std::uint8_t Pad37D[0x1a]; std::uint8_t Marker397; std::uint8_t Pad398[8]; std::uint8_t Flags;
};
FIELD(ListObject,VTable,0); FIELD(ListObject,Membership,0x18); FIELD(ListObject,CullObject,0x28); FIELD(ListObject,Id,0x50);
FIELD(ListObject,PlayerId,0x58); FIELD(ListObject,Combat,0xf0); FIELD(ListObject,Type,0x298); FIELD(ListObject,Mode,0x2b8);
FIELD(ListObject,Marker334,0x334); FIELD(ListObject,Marker335,0x335); FIELD(ListObject,Marker35E,0x35e);
FIELD(ListObject,Marker368,0x368); FIELD(ListObject,Marker37C,0x37c); FIELD(ListObject,Marker397,0x397); FIELD(ListObject,Flags,0x3a0);
void Add_Reference(ReferenceList* list,ListObject* object) {
    if(leaf::Attach_Intrusive_Membership_BP(list,object->Membership,1)==true) {
        // GameObjectClass primary slot 0 (14033fb50 -> 1401f92b0), AddRef.
        Slot<std::uint32_t(*)(void*)>(object,0)(object);
    }
}
void Append_Pointer(DynamicPointers& vector,void* object) {
    const auto capacity=static_cast<std::int32_t>(vector.CapacityFlags<<1)>>1;
    if(vector.Count>=capacity) {
        auto extra=capacity/10; if(extra<10) extra=10;
        leaf::Resize_Pointer_Vector_BV(&vector,static_cast<std::uint32_t>(capacity+extra),0,1);
    }
    vector.Data[vector.Count]=object; ++vector.Count;
}
}

namespace leaf {
void Shutdown_Console_QN(void* object) {
 engine::console::Shutdown_Resources(object);
}
REIMPL_REPLACE(0x14007d3a0,leaf::Shutdown_Console_QN);



void Restore_Object_Lists_QN(void* owner,void* object) {
    auto* s=static_cast<ObjectManager*>(owner); auto* o=static_cast<ListObject*>(object);
    if(o->Mode!=owner) gameobject::Set_Mode(static_cast<GameObjectClass*>(object),owner);
    if(!s->RetainId) { auto id=s->NextId; if(id==0x3ffffe) id=0x3fffff; s->NextId=id+1; o->Id=id; }
    else GameMode_Reserve_Object_Id(engine::modes::Manager_Field<void,0x0>(),static_cast<std::int32_t>(o->Id));
    Add_Reference(&s->All,o);
    const IntegerValue value{static_cast<std::int32_t>(o->Id),0,reinterpret_cast<Word>(object)};
    std::uint8_t result[0x20]; // original rsp+30 to saved xmm7 at rsp+50
    Insert_Integer_Pointer_QJ(&s->ById,result,&value);
    if(o->Marker37C!=0xff && o->Type->Kind980==0 && o->Type->Kind960==0) Attach_Intrusive_Membership_BP(&s->Marker37C,o->Membership,1);
    Add_Reference(&s->ByPlayer[o->PlayerId],o);
    auto addCull=[&](CullTree* tree) {
        // TreeCullClass slot 1 = 14020e600, Add_Object(this,CullObjectClass*).
        Slot<void(*)(void*,void*)>(tree,1)(tree,o->CullObject);
    };
    if((o->Flags&0x40)?o->Type->Cull42:o->Type->Cull41) { addCull(&s->PlayerCull[o->PlayerId]); addCull(s->AllCull); }
    const auto layer=static_cast<std::int32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),static_cast<std::uint8_t>(1)));
    if(s->SpaceCull && !o->Type->Cull54 && !o->Type->Cull56 && !o->Type->Cull57 && (static_cast<std::uint32_t>(layer)&0xffffffefu)) addCull(s->SpaceCull);
    if(s->SpecialCull && Any_Child_Or_Owner_Flag(object)) addCull(s->SpecialCull);
    if(o->Type->Range>0) Add_Reference(&s->PositiveRange,o);
    if(o->Type->Flag52) Add_Reference(&s->Flag52,o);
    if(o->Marker334!=0xff) Add_Reference(&s->Marker334,o);
    if(o->Marker368!=0xff) Add_Reference(&s->Marker368,o);
    if(o->Marker335!=0xff) Add_Reference(&s->Marker335,o);
    if(o->Type->Flag13) Add_Reference(&s->Flag13,o);
    if(o->Marker397!=0xff) Add_Reference(&s->Marker397,o);
    if(o->Type->Ability2>0 || o->Type->Ability1>0 || o->Type->Ability3>0) Add_Reference(&s->PositiveAbility,o);
    if(o->Marker35E!=0xff) Append_Pointer(s->Marker35E,object);
    if(o->Flags&2) { Slot<std::uint32_t(*)(void*)>(object,0)(object); Append_Pointer(s->Flag2,object); }
    if(o->Combat) {
        const float combat=o->Combat->Value;
        if(combat>0 && combat>0 && o->PlayerId>=0 && o->PlayerId<static_cast<std::int32_t>(*::players::Primary_Field<void**, 0x8>()-*::players::Primary_Field<void**>())) {
            ReferenceList* list=&s->Combat[o->PlayerId];
            if(list) {
                auto* data=gameobject::Create_Tactical_Combatant_Data(static_cast<GameObjectClass*>(object));
                reinterpret_cast<CombatData*>(data)->Value=combat; Add_Reference(list,o);
            }
        }
    }
}
REIMPL_REPLACE(0x1402b5ad0,leaf::Restore_Object_Lists_QN);

void Dispatch_Received_Events_QN(void* object) {
    auto* mode=*engine::modes::Manager_Field<ModeState*,0x38>();
    if(!mode || !mode->Enabled) return;
    events::Dispatch_Received_Events(object,true,*engine::modes::Manager_Field<std::int32_t,0x18>());
}
REIMPL_REPLACE(0x1402c2910,leaf::Dispatch_Received_Events_QN);

void Read_Perception_Name_Maps_QN(void* cursor,void* object) {
    auto* table=static_cast<Table*>(object);
    auto getName=[&](game_stl::String& text) { return static_cast<std::int32_t>(Xml_Cursor_Get_Name(cursor,reinterpret_cast<std::string*>(&text))); };
    auto next=[&]() { return static_cast<std::int32_t>(Xml_Cursor_Next_Sibling(cursor)); };
    for(;;) {
        game_stl::String name; name.Pointer=nullptr; name.Size=0; name.Capacity=15;
        if(getName(name)<0) { Free_String(name); return; }
        char* data=name.Capacity>=16?name.Pointer:name.Buffer;
        foundation::Uppercase(data); // _strupr
        std::uint64_t hash=0xcbf29ce484222325ull;
        data=name.Capacity>=16?name.Pointer:name.Buffer;
        for(std::uint64_t i=0;i<name.Size;++i) hash=(hash^static_cast<std::uint8_t>(data[i]))*0x100000001b3ull;
        const auto bits=static_cast<std::uint32_t>(hash)&0x7fffffffu;
        const auto mixed=(bits%127773u)*16807u-(bits/127773u)*2836u;
        const auto positive=static_cast<std::int32_t>(mixed)<0?mixed+0x7fffffffu:mixed;
        Position position;
        auto* found=static_cast<Position*>(Find_String_Bucket_Range_KZ_Entry(table,&position,&name,static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(positive)))));
        std::int32_t status;
        if(found->Found && found->Found!=table->Head) status=next();
        else {
            status=engine_xml::Enter(cursor);
            if(status<0) { next(); }
            else {
                Table values; Initialize_Table(values);
                std::int32_t token; // original out slot is deliberately uninitialized before String_To_Enum
                for(;;) {
                    game_stl::String entry; entry.Pointer=nullptr; entry.Size=0; entry.Capacity=15;
                    if(getName(entry)<0) { Free_String(entry); break; }
                    // EnumConversionClass<PerceptionTokenType> slot 4 = 1401dc260.
                    auto* tokens=*reinterpret_cast<game::EnumConversionClass<std::int32_t>**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
                    if(!tokens->String_To_Enum(&entry,&token)) status=next();
                    else {
                        game_stl::String number; number.Pointer=nullptr; number.Size=0; number.Capacity=15;
                        if(static_cast<std::int32_t>(Xml_Cursor_Get_Text(cursor,reinterpret_cast<std::string*>(&number)))<0) {
                            Free_String(number); number.Size=0; number.Capacity=15; number.Buffer[0]=0;
                            Free_String(entry); break;
                        }
                        const double value=foundation::Parse_Double(number.c_str());
                        IntegerValue pair; pair.Key=token; std::memcpy(&pair.Value,&value,8);
                        std::uint8_t out[0x10]; Insert_Integer_Pointer_QJ(&values,out,&pair);
                        status=next(); Free_String(number); number.Buffer[0]=0; number.Capacity=15; number.Size=0;
                    }
                    Free_String(entry); if(status<0) break;
                }
                NamedValues copy;
                leaf::Copy_String_Construct(&copy.Name,&name);
                // Copy the original hash traits, including the untouched padding.
                std::memcpy(&copy.Values,&values,8); copy.Values.Head=nullptr; copy.Values.Count=0;
                copy.Values.Head=static_cast<Link*>(game_stl::Game_New(0x20));
                copy.Values.Head->Next=copy.Values.Head; copy.Values.Head->Prev=copy.Values.Head;
                copy.Values.Mask=values.Mask; copy.Values.BucketCount=values.BucketCount; copy.Values.Buckets={nullptr,nullptr,nullptr};
                Assign_Qword_Storage_KO(&copy.Values.Buckets,static_cast<std::uint64_t>((reinterpret_cast<Word>(values.Buckets.Last)-reinterpret_cast<Word>(values.Buckets.First))>>3),reinterpret_cast<Word>(copy.Values.Head));
                Insert_Signed_Qword_Range_NG(&copy.Values,values.Head->Next,values.Head);
                const auto keyHash=reimpl::original<std::uint64_t(*)(void*,const void*)>(0x14011f9c0)(table,&copy);
                Position insert; Find_String_Bucket_Range_KZ_Entry(table,&insert,&copy,keyHash);
                if(!insert.Found) {
                    if(table->Count==0x249249249249249ull) { reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x140800768)); __assume(0); }
                    auto* node=static_cast<NameNode*>(game_stl::Game_New(0x70)); node->Name.Size=0; node->Name.Capacity=0;
                    std::memcpy(&node->Name,&copy.Name,0x20); copy.Name.Size=0; copy.Name.Capacity=15; copy.Name.Buffer[0]=0;
                    Move_Small_Hash_Map_KZ(&node->Values,&copy.Values);
                    auto count=table->Count;
                    if(To_Float(count+1)/To_Float(table->BucketCount)>table->MaxLoad) {
                        Grow_Name_Hash_QB(table); Position updated;
                        auto* range=static_cast<Position*>(Find_String_Bucket_Range_KZ_Entry(table,&updated,&node->Name,keyHash));
                        insert=*range; count=table->Count;
                    }
                    auto* before=insert.Before; auto* previous=before->Prev;
                    table->Count=count+1; node->Links.Next=before; node->Links.Prev=previous; previous->Next=&node->Links; before->Prev=&node->Links;
                    auto& bucket=table->Buckets.First[keyHash&table->Mask];
                    if(bucket.First==table->Head) { bucket.First=&node->Links; bucket.Last=&node->Links; }
                    else if(bucket.First==before) bucket.First=&node->Links;
                    else if(bucket.Last==previous) bucket.Last=&node->Links;
                }
                Destroy_Table(copy.Values); Free_String(copy.Name);
                engine_xml::Leave(cursor);
                status=next(); Destroy_Table(values);
            }
        }
        Free_String(name); if(status<0) return;
    }
}
REIMPL_REPLACE(0x1404e37b0,leaf::Read_Perception_Name_Maps_QN);

std::uint8_t GalacticPerceptionSystemClass_Save_QN(void* object,void* output,std::uint8_t flag) {
    auto* s=static_cast<Perception*>(object); auto* w=static_cast<ChunkWriterClass*>(output);
    std::uint8_t ok=static_cast<std::uint8_t>(AIPerceptionSystemClass_Save_NO(object,output,flag));
    ok&=static_cast<std::uint8_t>(w->Begin_Chunk(0x20000));
    const auto last=static_cast<std::int32_t>(s->Last-s->First)-1;
    for(std::int64_t i=last;i>=0;--i) {
        void* target=s->First[i]; if(!target) continue;
        ok&=static_cast<std::uint8_t>(w->Begin_Chunk(0x20000));
        // PlanetAITargetLocationClass slot 11 = 140665d80: AL save(this,writer).
        // The incoming third byte is passed too, exactly as at 1404e419c.
        ok&=Slot<std::uint8_t(*)(void*,void*,std::uint8_t)>(target,11)(target,output,flag);
        ok&=static_cast<std::uint8_t>(w->End_Chunk());
    }
    ok&=static_cast<std::uint8_t>(w->Begin_Chunk(0x20001)); ok&=static_cast<std::uint8_t>(Save_Global_Name_Maps_QL(output));
    ok&=static_cast<std::uint8_t>(w->End_Chunk()); ok&=static_cast<std::uint8_t>(w->Begin_Chunk(0x20006));
    ok&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(0)); ok&=static_cast<std::uint8_t>(w->Write(&s->FirstId,4,nullptr)); ok&=static_cast<std::uint8_t>(w->End_Micro_Chunk());
    ok&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(1)); ok&=static_cast<std::uint8_t>(w->Write(&s->SecondId,4,nullptr)); ok&=static_cast<std::uint8_t>(w->End_Micro_Chunk());
    ok&=static_cast<std::uint8_t>(w->End_Chunk()); ok&=static_cast<std::uint8_t>(w->End_Chunk()); return ok;
}
REIMPL_REPLACE(0x1404e4110,leaf::GalacticPerceptionSystemClass_Save_QN);

std::uint32_t GameObjectTypeWrapper_Load_QN(void* object,void* context,void* input) {
    auto* s=static_cast<TypeWrapper*>(object); auto* r=static_cast<ChunkReaderClass*>(input);
    std::uint8_t ok=1; void* type=nullptr;
    while(r->Open_Micro_Chunk()) {
        if(r->Cur_Micro_Chunk_Id()==0) { std::int32_t id=-1; ok&=static_cast<std::uint8_t>(r->Read(&id,4,nullptr)); type=id?Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),static_cast<std::uint32_t>(id)):nullptr; }
        r->Close_Micro_Chunk();
    }
    void* current=s->Type;
    if(current!=type) {
        // GameObjectTypeClass slots 1/0: Release/AddRef, 1401f92c0/1401f92b0.
        if(current) Slot<std::uint32_t(*)(void*)>(current,1)(current);
        s->Type=type; current=type;
        if(type) { Slot<std::uint32_t(*)(void*)>(type,0)(type); current=s->Type; }
    }
    s->Context=context;
    if(current && context) {
        DeferredReference value{type,context,object};
        std::uint8_t result[0x10]; // original rsp+20..30
        Insert_Pair_QJ(&engine::lua::Type_Wrapper_Cache(),result,&value);
    }
    return ok;
}
REIMPL_REPLACE(0x1406062c0,leaf::GameObjectTypeWrapper_Load_QN);

bool Load_Perception_Name_References_QN(void* object,void* input,std::uint32_t key) {
    auto* s=static_cast<ReferenceOwner*>(object); auto* r=static_cast<ChunkReaderClass*>(input);
    while(r->Open_Chunk()) {
        std::int32_t token=-1; game_stl::String name; name.Pointer=nullptr; name.Size=0; name.Capacity=15;
        while(r->Open_Micro_Chunk()) {
            if(r->Cur_Micro_Chunk_Id()==2) r->Read_String(reinterpret_cast<std::string*>(&name),nullptr);
            r->Close_Micro_Chunk();
        }
        // EnumConversionClass<PerceptionTokenType> slot 4, 1401dc260.
        auto* tokens=*reinterpret_cast<game::EnumConversionClass<std::int32_t>**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
        const bool known=tokens->String_To_Enum(&name,&token)&&token!=-1;
        const auto value=known?Lookup_Global_Hash_Value_KL(static_cast<std::uint32_t>(token)):0;
        if(!value) {
            std::fprintf(stderr,"Fork evaluator reference rejected: key=%u name=%s token=%d known=%u\n",key,name.c_str(),token,unsigned(known));
            r->Close_Chunk(); Free_String(name); return false;
        }
        const auto bucket=s->References.Buckets.First[Integer_Hash(key)&s->References.Mask];
        Link* node=bucket.Last; bool found=false;
        if(node!=s->References.Head) {
            while(reinterpret_cast<IntegerNode*>(node)->Value.Key>static_cast<std::int32_t>(key)) {
                if(node==bucket.First) break;
                node=node->Prev;
            }
            found=reinterpret_cast<IntegerNode*>(node)->Value.Key==static_cast<std::int32_t>(key) && node!=s->References.Head;
        }
        if(!found) {
            engine::ai::Player_Restore::Borrow_Global(reinterpret_cast<void*>(value));
            const IntegerValue pair{static_cast<std::int32_t>(key),0,value}; std::uint8_t result[0x10]; Insert_Integer_Pointer_QJ(&s->References,result,&pair); }
        r->Close_Chunk(); Free_String(name);
    }
    return true;
}
REIMPL_REPLACE(0x14064e3f0,leaf::Load_Perception_Name_References_QN);

bool Can_Intercept_Moving_Object_QN(void*,void* object,void* target) {
    auto* a=static_cast<MovingObject*>(object); auto* b=static_cast<MovingObject*>(target);
    if(!a || !b || (a->Flags&2) || (b->Flags&2) || a->Type->MovementKind==9) return false;
    const float own=collision::Collision_Type_Speed(a->Type,a); const float other=collision::Collision_Type_Speed(b->Type,b);
    // GameModeClass slot 69 (Land 1403b8070 / Space 1404d77d0 / base zero).
    void* system=game::Active_Game_Mode()->Get_Movement_Coordinator_System(); if(!system) return false;
    void* ownGroup=Find_Group_For_Object_BX(system,a); void* otherGroup=Find_Group_For_Object_BX(system,b);
    auto path=gameobject::Locomotor_Formation;
    void* ownPath=path(system,a); void* otherPath=path(system,b);
    auto speed=&::tiny::Get_Float_Field<0x21c>;
    float ownSpeed=ownPath?speed(ownPath):own; float otherSpeed=otherPath?speed(otherPath):other;
    if(ownSpeed<0) ownSpeed=own; if(otherSpeed<0) otherSpeed=other;
    // COMISS JBE includes unordered, as does MINSS's second-operand choice.
    if(otherSpeed>ownSpeed && (!ownGroup || ownGroup!=otherGroup)) return false;
    const float half=ownSpeed*0.5f; const float reduction=half<otherSpeed?half:otherSpeed;
    if(reduction>ownSpeed || ownSpeed==0) return false;
    const float relative=ownSpeed-reduction; if(relative==0 || !a->Behavior || a->Behavior->Disabled) return false;
    const float remaining=Sum_Remaining_Paths_QL(a->Behavior,a->Position)/ownSpeed;
    const float x=a->Position[0]-b->Position[0],y=a->Position[1]-b->Position[1],z=a->Position[2]-b->Position[2];
    const float distance=foundation::Square_Root((x*x+y*y)+z*z);
    const float ownRadius=GameObject_Get_Bounds_Radius_OV(a);
    const float first=ownRadius+distance;
    const float otherRadius=GameObject_Get_Bounds_Radius_OV(b);
    if((otherRadius+first)/relative>remaining) return false;
    if(ownGroup && ownGroup==otherGroup && ownPath && otherPath) {
        auto priority=&::tiny::Get_Dword_Field<0x23c>;
        const auto otherPriority=priority(otherPath); const auto ownPriority=priority(ownPath);
        if(otherPriority<=ownPriority) return false;
    }
    return true;
}
REIMPL_REPLACE(0x140683260,leaf::Can_Intercept_Moving_Object_QN);
} // namespace leaf
