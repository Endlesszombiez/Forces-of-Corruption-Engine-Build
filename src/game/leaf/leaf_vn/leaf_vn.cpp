#include "game/leaf/leaf_ad/leaf_api_ad.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/foundation/modifier_reduction.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/ui/named_category_count.hpp"
#include "game/render/weather.hpp"
#include "game/audio/speech_database.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/foundation/type_tag_registry.hpp"
#include <exception>
#include "game/foundation/property_registry.hpp"
#include "game/render/shadow_materials.hpp"
#include "game/render/renderable.hpp"
#include "game/foundation/path.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/byte_calculation.hpp"
#include "game/events/queue.hpp"
#include "game/foundation/random_state.hpp"
#include "game/foundation/tokenization.hpp"
#include "game/foundation/string_case.hpp"
#include "game/render/cull_tree.hpp"
#include "game/render/model_access.hpp"
#include "game/localization/database.hpp"
#include "game/xml/document.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "leaf_api_vn.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/collision/collision_common.hpp"
#include "game/collision/static_query_storage.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_ui/leaf_api_ui.hpp"
#include "game/core/debug.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include <intrin.h>
#include <cmath>
#include "game/leaf/leaf_bi/leaf_api_bi.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_vi/leaf_api_vi.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_jt/leaf_api_jt.hpp"
#include "game/leaf/leaf_qh/leaf_api_qh.hpp"
#include "game/leaf/leaf_ux/leaf_api_ux.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// Original template names unknown: MSVC tree node headers, confirmed by
// the nil byte at +0x19 and left/right links at +0/+0x10.
struct NameNode {
    NameNode* Left; NameNode* Parent; NameNode* Right;
    std::uint8_t Color, Nil, Pad1a[6];
    game_stl::String Name;
    std::uint8_t Tail[0x38];
};
static_assert(offsetof(NameNode, Left)==0);
static_assert(offsetof(NameNode, Right)==0x10);
static_assert(offsetof(NameNode, Nil)==0x19);
static_assert(offsetof(NameNode, Name)==0x20);
static_assert(sizeof(NameNode)==0x78);
struct KeyRecord {
    std::uint32_t Keys[3]; std::uint8_t Pad0c[4]; std::uint8_t ObjectKey[0x20];
};
static_assert(offsetof(KeyRecord,ObjectKey)==0x10);
static_assert(sizeof(KeyRecord)==0x30);
struct CopyNode {
    CopyNode* Left; CopyNode* Parent; CopyNode* Right;
    std::uint8_t Color, Nil, Pad1a[6];
    std::uint32_t Key; std::uint8_t Pad24[4]; game_stl::Vector<KeyRecord> Records;
};
static_assert(offsetof(CopyNode,Left)==0);
static_assert(offsetof(CopyNode,Parent)==8);
static_assert(offsetof(CopyNode,Right)==0x10);
static_assert(offsetof(CopyNode,Color)==0x18);
static_assert(offsetof(CopyNode,Nil)==0x19);
static_assert(offsetof(CopyNode,Key)==0x20);
static_assert(offsetof(CopyNode,Records)==0x28);
static_assert(sizeof(CopyNode)==0x40);
struct ValueObject {
    void** Vtable; std::uint8_t Pad08[0x320]; std::uint32_t Value;
    std::uint8_t Pad32c[0x1c]; std::uint8_t Aggregate;
};
static_assert(offsetof(ValueObject,Value)==0x328);
static_assert(offsetof(ValueObject,Aggregate)==0x348);
struct TypeLink { void* Name; TypeLink* Next; };
static_assert(offsetof(TypeLink,Next)==8);
struct Resource { void** Vtable; std::uint8_t Pad08[0x28]; std::uint8_t Flags; };
static_assert(offsetof(Resource,Flags)==0x30);
struct BinaryNode { std::uint32_t Values[4]; BinaryNode* Left; BinaryNode* Right; std::uint64_t Saved; };
static_assert(offsetof(BinaryNode,Values)==0);
static_assert(offsetof(BinaryNode,Left)==0x10);
static_assert(offsetof(BinaryNode,Right)==0x18);
static_assert(offsetof(BinaryNode,Saved)==0x20);
static_assert(sizeof(BinaryNode)==0x28);
}
namespace leaf {
void Erase_Name_Tree_VN(void* tree, void* allocator, void* object) {
    auto* node=static_cast<NameNode*>(object);
    while(!node->Nil) {
        Erase_Name_Tree_VN(tree,allocator,node->Right);
        auto* left=node->Left;
        game_stl::Tidy(&node->Name);
        game_stl::Game_Delete(node,0x78);
        node=left;
    }
}
REIMPL_REPLACE(0x1402608d0,leaf::Erase_Name_Tree_VN);
void* Copy_Object_Key_Tree_VN(void* tree, void* object, void* parent, std::uint8_t mode) {
    auto* source=static_cast<CopyNode*>(object);
    auto* head=*static_cast<CopyNode**>(tree);
    auto* result=head;
    if(!source->Nil) {
        auto* node=static_cast<CopyNode*>(game_stl::Game_New(0x40));
        node->Key=source->Key;
        node->Records={nullptr,nullptr,nullptr};
        auto* first=source->Records.First;
        auto* last=source->Records.Last;
        if(first!=last) {
            const auto count=static_cast<std::uint64_t>(last-first);
            if(count>0x555555555555555ull) {
                reimpl::original<void(*)()>(0x1400225f0)(); __assume(0);
            }
            auto* storage=static_cast<KeyRecord*>(game_stl::Allocate_Bytes(count*0x30));
            node->Records={storage,storage,storage+count};
            auto* dest=storage;
            do {
                dest->Keys[0]=first->Keys[0]; dest->Keys[1]=first->Keys[1]; dest->Keys[2]=first->Keys[2];
                Copy_Object_Key_Record_Entry(dest->ObjectKey,first->ObjectKey);
                ++first; ++dest;
            } while(first!=last);
            node->Records.Last=dest;
        }
        node->Left=head; node->Right=head; node->Color=0; node->Nil=0;
        node->Parent=static_cast<CopyNode*>(parent); node->Color=source->Color;
        if(head->Nil) result=node;
        // FH4 IP states: try begins at 0x140084d89 and ends at 0x140084db7.
        // Catch funclet 0x1407e2990 destroys the linked subtree, then rethrows.
        try {
            node->Left=static_cast<CopyNode*>(Copy_Object_Key_Tree_VN(tree,source->Left,node,mode));
            node->Right=static_cast<CopyNode*>(Copy_Object_Key_Tree_VN(tree,source->Right,node,mode));
        } catch (...) {
            void* allocator=Identity_SE(tree);
            ::engine::modifiers::Erase_Modifier_Tree(tree,allocator,result);
            throw;
        }
    }
    return result;
}
REIMPL_REPLACE(0x140084c10,leaf::Copy_Object_Key_Tree_VN);
std::uint32_t Sum_Object_Value_VN(void* object) {
    auto* self=static_cast<ValueObject*>(object);
    std::uint32_t value=self->Value;
    if(self->Aggregate!=0xff) {
        // signature from call site 0x1403972e7: rcx object, edx interface 0x16.
        using Query=void*(*)(void*,std::uint32_t);
        void* members=reinterpret_cast<Query>(self->Vtable[2])(object,0x16);
        for(std::int32_t i=0;i<collision::Interface_Member_Count(members);++i) {
            void* child=collision::Interface_Member_At(members,i);
            if(child) value+=Sum_Object_Value_VN(child);
        }
    }
    return value;
}
REIMPL_REPLACE(0x1403972c0,leaf::Sum_Object_Value_VN);
void Set_Resource_Prefix_Visibility_VN(void* object,const char* prefix,std::uint8_t visible) {
    const auto length=static_cast<std::int32_t>(std::strlen(prefix));
    const auto count=static_cast<std::int32_t>(engine::graphics::Hierarchy_Count_As<std::int64_t>(object));
    for(std::int32_t i=0;i<count;++i) {
        auto* child=static_cast<Resource*>(Pair16_Value_At(object,i));
        if(!child) continue;
        // signature from call sites 0x1402667fc/81a: only rcx is defined.
        using GetType=TypeLink*(*)(void*);
        auto get_type=reinterpret_cast<GetType>(child->Vtable[4]);
        Resource* mesh=nullptr;
        for(auto* type=get_type(child);type;type=type->Next) {
            if(type==engine::graphics::Emitter_Type<TypeLink>()) {mesh=child;break;}
        }
        Resource* container=nullptr;
        for(auto* type=get_type(child);type;type=type->Next) {
            if(type==engine::graphics::Hierarchy_Type<TypeLink>()) {container=child;break;}
        }
        if(mesh) {
            // signature from call site 0x14026684b: rcx mesh, rax string result.
            using GetName=const char*(*)(void*);
            const char* name=reinterpret_cast<GetName>(mesh->Vtable[6])(mesh);
            if(foundation::Compare_Case_Insensitive_Bounded(name,prefix,static_cast<std::size_t>(static_cast<std::int64_t>(length)))==0) {
                mesh->Flags &= 0xfe; mesh->Flags |= static_cast<std::uint8_t>(visible^1);
            }
        } else if(container) Set_Resource_Prefix_Visibility_VN(container,prefix,visible);
    }
}
REIMPL_REPLACE(0x140266790,leaf::Set_Resource_Prefix_Visibility_VN);
std::uint32_t Load_Binary_Tree_VN(void* object,void* stream) {
    auto* node=static_cast<BinaryNode*>(object);
    auto* reader=static_cast<ChunkReaderClass*>(stream);
    std::uint8_t success=1;
    while(reader->Open_Chunk()) {
        const auto id=reader->Cur_Chunk_Id();
        if(id==0) {
            std::uint8_t part=1;
            while(reader->Open_Micro_Chunk()) {
                const auto micro=reader->Cur_Micro_Chunk_Id();
                if(micro==1) {
                    std::uint8_t read=static_cast<std::uint8_t>(reader->Read(&node->Values[0],4,nullptr))&1;
                    read &= static_cast<std::uint8_t>(reader->Read(&node->Values[1],4,nullptr));
                    read &= static_cast<std::uint8_t>(reader->Read(&node->Values[2],4,nullptr));
                    read &= static_cast<std::uint8_t>(reader->Read(&node->Values[3],4,nullptr));
                    part &= read;
                } else if(micro==2) {
                    part &= static_cast<std::uint8_t>(reader->Read(&node->Saved,8,nullptr));
                    if(node->Saved) foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&node->Saved),node->Saved,0,0);
                } else part=0;
                reader->Close_Micro_Chunk();
            }
            success &= part;
        } else if(id==1 || id==2) {
            auto* child=static_cast<BinaryNode*>(game_stl::Game_New(0x28));
            if(child) std::memset(child,0,0x28);
            if(id==1) node->Left=child; else node->Right=child;
            success &= static_cast<std::uint8_t>(Load_Binary_Tree_VN(child,stream));
        } else success=0;
        reader->Close_Chunk();
    }
    return success;
}
REIMPL_REPLACE(0x1406b4590,leaf::Load_Binary_Tree_VN);
}

namespace {
// Lua value layout: vptr and ownership word, then a vector/string/double/int
// payload at +0x10. Original concrete type names unknown.
struct ScriptValue {
    void** Vtable; std::uint64_t Ownership;
    union Payload {
        game_stl::Vector<ScriptValue*> Children;
        game_stl::String Text;
        double Number;
        std::int32_t Integer;
    } Data;
};
static_assert(offsetof(ScriptValue,Vtable)==0);
static_assert(offsetof(ScriptValue,Data)==0x10);
void Append_String_VN(game_stl::String* text,const char* source,std::uint64_t length) {
    if(text->Capacity-text->Size<length) {
        leaf::Grow_String_Append_SW(text,length,0,source,length);
    } else {
        char* out=text->Capacity>=16?text->Pointer:text->Buffer;
        auto old=text->Size; text->Size=old+length;
        std::memmove(out+old,source,static_cast<std::size_t>(length)); out[old+length]=0;
    }
}
void Assign_String_VN(game_stl::String* text,const char* source,std::uint64_t length) {
    leaf::Assign_String_TA(text,source,length);
}
using PrintValue=void(*)(void*,std::uint32_t,void*);
void Print_Script_Value_VN(void* owner,std::uint32_t key,void* object,std::uintptr_t buffer_va,
                           PrintValue recurse) {
    auto* value=static_cast<ScriptValue*>(object);
    // signature from entry call sites 0x14072fbd8/1406d2b58/140650238:
    // rcx = value, edx = incoming key, r8 = incoming value; eax is type.
    using Type=std::int32_t(*)(void*,std::uint32_t,void*);
    const auto type=reinterpret_cast<Type>(value->Vtable[5])(value,key,value);
    if(type==2) {
        // signature from call sites 0x14073021c/267 and corresponding copies:
        // only rcx is defined after the preceding calls (slot 0 begin, 1 end).
        using Scope=void(*)(void*);
        reinterpret_cast<Scope>(value->Vtable[0])(value);
        for(std::uint32_t i=0;i<static_cast<std::uint64_t>(value->Data.Children.Last-value->Data.Children.First);++i) {
            auto* child=value->Data.Children.First[i];
            if(child) recurse(owner,key,child);
        }
        reinterpret_cast<Scope>(value->Vtable[1])(value);
        return;
    }
    if(type!=4 && type!=6 && type!=10) return;
    game_stl::String scalar;
    char* buffer=reimpl::at<char>(buffer_va);
    if(type==4 || type==10) {
        if(type==4) leaf::Format_Narrow_Unbounded_Flagged_IY(buffer,"%f",value->Data.Number);
        else leaf::Format_Narrow_Unbounded_Flagged_IY(buffer,"%d",value->Data.Integer);
        game_stl::Construct_Empty(&scalar);
        Assign_String_VN(&scalar,buffer,std::strlen(buffer));
    }
    game_stl::String separator;
    game_stl::Construct_Empty(&separator); separator.Size=2;
    separator.Buffer[0]=':'; separator.Buffer[1]=' '; separator.Buffer[2]=0;
    game_stl::String key_text;
    void* strings=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
    // signature from call sites 0x14072fc79/fe3a/73008e and identical copies:
    // rcx string table, rdx 0x20-byte output, r8d key; rax output pointer.
    using Lookup=void*(*)(void*,void*,std::uint32_t);
    void* name=reinterpret_cast<Lookup>((*static_cast<void***>(strings))[5])(strings,&key_text,key);
    game_stl::String joined;
    leaf::Concatenate_Moved_Strings_SV(&joined,0,name,&separator); // second parameter is unused
    game_stl::String line;
    if(type==6) {
        auto* appended=static_cast<game_stl::String*>(
            joined.Capacity-joined.Size<value->Data.Text.Size
            ?leaf::Grow_String_Append_SW(&joined,value->Data.Text.Size,0,value->Data.Text.c_str(),value->Data.Text.Size)
            :nullptr);
        if(!appended) {Append_String_VN(&joined,value->Data.Text.c_str(),value->Data.Text.Size);appended=&joined;}
        line=*appended; game_stl::Construct_Empty(appended);
    } else leaf::Concatenate_Moved_Strings_SV(&line,0,&joined,&scalar);
    leaf::Append_Console_Line_UT(engine::ai::Get_Diagnostics_Manager(),&line);
    game_stl::Tidy(&line); game_stl::Tidy(&joined); game_stl::Tidy(&key_text);
    game_stl::Tidy(&separator);
    if(type!=6) game_stl::Tidy(&scalar);
}
}
namespace leaf {
void Print_Script_Value_A_VN(void* owner,std::uint32_t key,void* value) {
    Print_Script_Value_VN(owner,key,value,0x140b3b048,Print_Script_Value_A_VN);
}
REIMPL_REPLACE(0x14072fbb0,leaf::Print_Script_Value_A_VN);
void Print_Script_Value_B_VN(void* owner,std::uint32_t key,void* value) {
    Print_Script_Value_VN(owner,key,value,0x140b3a8f0,Print_Script_Value_B_VN);
}
REIMPL_REPLACE(0x1406d2b30,leaf::Print_Script_Value_B_VN);
void Print_Script_Value_C_VN(void* owner,std::uint32_t key,void* value) {
    Print_Script_Value_VN(owner,key,value,0x140b399e0,Print_Script_Value_C_VN);
}
REIMPL_REPLACE(0x140650210,leaf::Print_Script_Value_C_VN);
}

namespace {
void Upper_String_VN(game_stl::String* text,char* buffer) {
    if(text->Size>=0x400) return;
    const char* input=text->c_str();
    char* out=buffer; do {*out=*input;++out;} while(*input++);
    foundation::Uppercase(buffer);
    Assign_String_VN(text,buffer,std::strlen(buffer));
}
void Xml_Name_VN(void* cursor,game_stl::String* out) {
    leaf::Xml_Cursor_Get_Name(cursor,reinterpret_cast<std::string*>(out));
}
void Xml_Text_VN(void* cursor,game_stl::String* out) {
    leaf::Xml_Cursor_Get_Text(cursor,reinterpret_cast<std::string*>(out));
}
bool Xml_Has_Children_VN(void* cursor) {return engine_xml::Has_Children(cursor);}
std::int32_t Xml_Enter_VN(void* cursor) {return static_cast<std::int32_t>(leaf::Xml_Cursor_Enter_First_Child_KS_Entry(cursor));}
void Xml_Leave_VN(void* cursor) {leaf::Xml_Cursor_Exit_To_Parent_KS_Entry(cursor);}
bool Equals_VN(const game_stl::String& s,const char* value,std::size_t length) {
    return s.Size==length && std::memcmp(s.c_str(),value,length)==0;
}
bool Dispatch_XML_VN(std::uintptr_t va,game_stl::String* key,game_stl::String* value,void* object,void* cursor) {
    using Fn=bool(*)(void*,void*,void*,void*,void*,std::uint8_t);
    return reimpl::original<Fn>(va)(static_cast<void*>(foundation::Property_Indexes()),key,value,object,cursor,0);
}
struct WeatherRecord { std::uint8_t Pad00[0xc]; std::int32_t Phase; std::uint8_t Pad10[8]; game_stl::String Name; };
static_assert(offsetof(WeatherRecord,Phase)==0xc);
static_assert(offsetof(WeatherRecord,Name)==0x18);
struct SpeechRecord {game_stl::String Name;std::uint32_t Crc;};
static_assert(offsetof(SpeechRecord,Name)==0);
static_assert(offsetof(SpeechRecord,Crc)==0x20);
}
namespace leaf {
std::uint32_t Checksum_XML_Subtree_VN(void* owner,void* cursor,std::uint32_t sum) {
    if(!cursor)return sum;
    auto& depth=foundation::Type_Checksum_Depth();auto* doc=static_cast<engine_xml::Document*>(cursor);
    struct Guard{engine_xml::Document* Doc;engine_xml::Node* Selected;std::int32_t& Depth;std::int32_t Saved;int Exceptions=std::uncaught_exceptions();~Guard(){Depth=Saved;if(std::uncaught_exceptions()>Exceptions)Doc->Selected=Selected;}} guard{doc,doc->Selected,depth,depth};
    if(!depth){std::string attribute;engine_xml::Lookup(cursor,"Name",&attribute);sum+=crc32_bytes_Entry(attribute.data(),static_cast<std::uint32_t>(attribute.size()),0);}
    for(;;){
        std::string name,text;engine_xml::Name(cursor,&name);engine_xml::Text(cursor,&text);
        sum+=crc32_bytes_Entry(name.data(),static_cast<std::uint32_t>(name.size()),0);
        sum+=crc32_bytes_Entry(text.data(),static_cast<std::uint32_t>(text.size()),0);
        if(Xml_Has_Children_VN(cursor)){auto result=Xml_Enter_VN(cursor);if(result>=0&&result!=1){++depth;sum+=Checksum_XML_Subtree_VN(owner,cursor,sum);Xml_Leave_VN(cursor);--depth;}}
        if(depth<=0||Xml_Cursor_Next_Sibling(cursor)!=0)return sum;
    }
}
REIMPL_REPLACE(0x140370360,leaf::Checksum_XML_Subtree_VN);
void Parse_Shadow_Blob_XML_VN(void* owner,void* cursor,void* record) {
 if(!cursor)return;
 auto& depth=engine::graphics::Shadow_Material_Parse_Depth();char buffer[1024];
 struct Text{game_stl::String Value;Text(){game_stl::Construct_Empty(&Value);}~Text(){game_stl::Tidy(&Value);}};
 if(depth==0){Text name;std::string attribute;Lookup_Text_Attribute_BP(cursor,"name",&attribute);Assign_String_VN(&name.Value,attribute.c_str(),attribute.size());Upper_String_VN(&name.Value,buffer);if(record!=&name.Value)Assign_String_VN(static_cast<game_stl::String*>(record),name.Value.c_str(),name.Value.Size);}
 for(;;){
  Text key,value;std::string text;engine_xml::Name(cursor,&text);Assign_String_VN(&key.Value,text.c_str(),text.size());Upper_String_VN(&key.Value,buffer);
  engine_xml::Text(cursor,&text);Assign_String_VN(&value.Value,text.c_str(),text.size());Upper_String_VN(&value.Value,buffer);
  if(value.Value.Size){
   if(Equals_VN(value.Value,"TBD",3))Debug_Printf("Warning: ShadowBlobManagerClass::Parse_Database_Entry() - key %s value is TBD.\n",key.Value.c_str());
   else Parse_Shadow_Blob_Entry_UI(owner,&key.Value,&value.Value,record);
  }
  if(Xml_Has_Children_VN(cursor)){
   auto result=Xml_Enter_VN(cursor);
   if(result>=0&&result!=1){
    struct Level{void* Cursor;std::int32_t& Depth;Level(void* c,std::int32_t& d):Cursor(c),Depth(d){++Depth;}~Level(){Xml_Leave_VN(Cursor);--Depth;}} level(cursor,depth);
    Parse_Shadow_Blob_XML_VN(owner,cursor,record);
   }
  }
  if(depth<=0||Xml_Cursor_Next_Sibling(cursor)!=0)return;
 }
}
REIMPL_REPLACE(0x1404279a0,leaf::Parse_Shadow_Blob_XML_VN);
void Parse_Speech_Event_XML_VN(void* object,void* cursor) {
    audio::Parse_Speech_Event(*static_cast<audio::Speech_Event*>(object),cursor);
}
REIMPL_REPLACE(0x14052cb50,leaf::Parse_Speech_Event_XML_VN);
void Parse_Weather_Pattern_XML_VN(void* object,void* cursor) {
    engine::graphics::Parse_Weather_Phase(object,cursor);
}
REIMPL_REPLACE(0x1406b6e90,leaf::Parse_Weather_Pattern_XML_VN);
}

namespace {
struct QueryType {std::uint8_t Pad00[0x56];std::uint8_t Selectable;};
static_assert(offsetof(QueryType,Selectable)==0x56);
struct QueryObject {
    void** Vtable;std::uint8_t Pad08[0x70];float Position[2];
    std::uint8_t Pad80[0x70];void* State;
    std::uint8_t Padf8[0x1a0];QueryType* Type;
    std::uint8_t Pad2a0[0xa2];std::uint8_t HasState;
    std::uint8_t Pad343[5];std::uint8_t Aggregate;
};
static_assert(offsetof(QueryObject,Vtable)==0);
static_assert(offsetof(QueryObject,Position)==0x78);
static_assert(offsetof(QueryObject,State)==0xf0);
static_assert(offsetof(QueryObject,Type)==0x298);
static_assert(offsetof(QueryObject,HasState)==0x342);
static_assert(offsetof(QueryObject,Aggregate)==0x348);
struct ObjectManager {void** Vtable;std::uint8_t Pad08[0x10];void* Registry;};
static_assert(offsetof(ObjectManager,Vtable)==0);
static_assert(offsetof(ObjectManager,Registry)==0x18);
void* Query_Interface_VN(void* object,std::uint32_t id) {
    using Fn=void*(*)(void*,std::uint32_t);
    // signature from call sites 0x14039a85e/14039b58d and other queries:
    // rcx receiver, edx interface id; rax pointer result.
    return reinterpret_cast<Fn>((*static_cast<void***>(object))[2])(object,id);
}
struct BoundsElement {std::uint8_t Pad00[0x20];void* Owner;std::uint8_t Pad28[4];float Center[3];float Extent[3];};
static_assert(offsetof(BoundsElement,Owner)==0x20);
static_assert(offsetof(BoundsElement,Center)==0x2c);
static_assert(offsetof(BoundsElement,Extent)==0x38);
struct BoundsNode {
    float Center[3];float Extent[3];game_stl::Vector<BoundsElement*> Elements;
    BoundsNode* Children[2];void* Parent;std::uint16_t Retain;
};
static_assert(offsetof(BoundsNode,Center)==0);
static_assert(offsetof(BoundsNode,Extent)==0xc);
static_assert(offsetof(BoundsNode,Elements)==0x18);
static_assert(offsetof(BoundsNode,Children)==0x30);
static_assert(offsetof(BoundsNode,Parent)==0x40);
static_assert(offsetof(BoundsNode,Retain)==0x48);
}
namespace leaf {
bool Object_Or_Children_In_Region_VN(void* object) {
    auto* self=static_cast<QueryObject*>(object);
    if(self->Aggregate!=0xff) {
        void* members=Query_Interface_VN(object,0x16);
        if(members) for(std::int32_t i=0;i<collision::Interface_Member_Count(members);++i) {
            void* child=collision::Interface_Member_At(members,i);
            if(child && Object_Or_Children_In_Region_VN(child)) return true;
        }
        return false;
    }
    if(self->HasState!=0xff) return self->State && Ratio_100_Below_Limit(self->State);
    auto* manager=*engine::modes::Manager_Field<ObjectManager*,0x38>();
    if(!manager) return false;
    // signature from call site 0x14039a8f0: rcx manager; rax spatial service.
    using GetSpatial=void*(*)(void*);
    auto* service=reinterpret_cast<GetSpatial>(manager->Vtable[0x238/8])(manager);
    if(!service) return false;
    // Ion storms and asteroid fields have independent scratch lists.
    // The collector clears the logical length while retaining capacity.
    auto* ids=&collision::Ion_Storm_Mask_Ids();
    Collect_Matching_Mask_Ids_TZ(service,8,ids);
    const float point[2]={self->Position[0],self->Position[1]};
    for(std::size_t i=0;i<ids->size();++i) {
        auto* current=*engine::modes::Manager_Field<ObjectManager*,0x38>();
        auto* candidate=static_cast<QueryObject*>(::collision::Find_Object_By_Id(current->Registry,ids->First[i]));
        if(candidate && candidate->Type->Selectable) {
            alignas(8) std::uint8_t rectangle[0x20]; // original rsp+20..40
            Construct_Rotated_Bounds_KR(candidate,rectangle);
            if(Oriented_Rect_Contains_Point_BV(rectangle,point)) return true;
        }
    }
    return false;
}
REIMPL_REPLACE(0x14039a840,leaf::Object_Or_Children_In_Region_VN);
void Flatten_Bounds_Tree_VN(void* object) {engine::graphics::Flatten_Cull_Tree(object);}
}

namespace {
template<class Fn> Fn Import_VN(reimpl::Import va) {return *reimpl::at<Fn>(va);}
void Copy_Path_VN(char* out,const char* text) {Import_VN<decltype(&lstrcpyA)>(reimpl::Import::KERNEL32_lstrcpyA)(out,text);}
void Append_Path_VN(char* out,const char* text) {Import_VN<decltype(&lstrcatA)>(reimpl::Import::KERNEL32_lstrcatA)(out,text);}
bool Dot_Path_VN(const char* name) {return name[0]=='.' && (name[1]==0 || (name[1]=='.' && name[2]==0));}
void Find_Error_VN() {
    // Recovered formatter is wide; the original supplies this narrow message.
    reimpl::original<std::int32_t(*)(const wchar_t*,...)>(0x1401be8c0)(reimpl::at<const wchar_t>(0x14084e870));
}
struct QueuedPath {char Name[260];};
static_assert(sizeof(QueuedPath)==0x104);
}
namespace leaf {
void Delete_Texture_Files_Recursive_VN(const char* path) {
    char full[272],suffix[272];WIN32_FIND_DATAA data;
    Copy_Path_VN(full,path);Append_Path_VN(full,"\\*.*");
    HANDLE find=Import_VN<decltype(&FindFirstFileA)>(reimpl::Import::KERNEL32_FindFirstFileA)(full,&data);
    if(find==INVALID_HANDLE_VALUE) return;
    do {
        Copy_Path_VN(suffix,"\\");Append_Path_VN(suffix,data.cFileName);
        Copy_Path_VN(full,path);Append_Path_VN(full,suffix);
        if(!Dot_Path_VN(data.cFileName) && std::strcmp(suffix,*reimpl::at<const char*>(0x140a13570))!=0) {
            if(data.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY) Delete_Texture_Files_Recursive_VN(full);
            else if(foundation::Find_Substring(full,".tga") ||
                    foundation::Find_Substring(full,".TGA")) {
                Import_VN<decltype(&SetFileAttributesA)>(reimpl::Import::KERNEL32_SetFileAttributesA)(full,data.dwFileAttributes&~DWORD{3});
                if(!Import_VN<decltype(&DeleteFileA)>(reimpl::Import::KERNEL32_DeleteFileA)(full)) Show_Last_System_Error();
            }
        }
    } while(Import_VN<decltype(&FindNextFileA)>(reimpl::Import::KERNEL32_FindNextFileA)(find,&data));
    if(Import_VN<decltype(&GetLastError)>(reimpl::Import::KERNEL32_GetLastError)()!=ERROR_NO_MORE_FILES) {Find_Error_VN();return;}
    Import_VN<decltype(&FindClose)>(reimpl::Import::KERNEL32_FindClose)(find);
}
REIMPL_REPLACE(0x1401be6e0,leaf::Delete_Texture_Files_Recursive_VN);
void Copy_Newer_Files_Recursive_VN(const char* source,const char* destination,std::uint8_t recursive,std::uint8_t queue) {
    char target[272],input[272],directory[272],scratch[272];WIN32_FIND_DATAA data;
    const char* slash="\\";
    Copy_Path_VN(target,destination);Append_Path_VN(target,slash);Create_Path_Prefixes_PB(target);
    Copy_Path_VN(input,source);Append_Path_VN(input,slash);Append_Path_VN(input,"*.*");
    HANDLE find=Import_VN<decltype(&FindFirstFileA)>(reimpl::Import::KERNEL32_FindFirstFileA)(input,&data);
    if(find==INVALID_HANDLE_VALUE) return;
    do {
        Copy_Path_VN(input,source);Append_Path_VN(input,slash);Append_Path_VN(input,data.cFileName);
        if(Dot_Path_VN(data.cFileName)) continue;
        Copy_Path_VN(target,destination);Append_Path_VN(target,slash);Copy_Path_VN(directory,target);Append_Path_VN(target,data.cFileName);
        if(data.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY) {
            if(recursive) Copy_Newer_Files_Recursive_VN(input,target,recursive,0);
        } else {
            bool copy=false;
            {
                FileClass src(input);FileClass dst(target);
                bool opened=dst.FileClass::Open(0,false);
                if(!opened) {
                    Copy_Path_VN(scratch,target);
                    foundation::Tokenize(scratch,".");
                    Append_Path_VN(scratch,".dds");
                    opened=dst.FileClass::Open_Name(scratch,0,false,false);
                }
                if(!opened) copy=true;
                else if(src.FileClass::Open(0,false)) {
                    const auto source_time=src.FileClass::Get_Date_Time();src.FileClass::Close();
                    const auto target_time=dst.FileClass::Get_Date_Time();dst.FileClass::Close();
                    copy=target_time<source_time;
                }
            }
            if(copy) {
                const DWORD attributes=data.dwFileAttributes&~DWORD{3};
                if(queue) {
                    Copy_Path_VN(scratch,input);
                    auto* paths=reimpl::at<game_stl::Vector<QueuedPath>>(0x140a784e8);
                    if(paths->Last==paths->End) Insert_Record260_SK(paths,paths->Last,scratch);
                    else {std::memcpy(paths->Last,scratch,0x104);++paths->Last;}
                } else if(!Import_VN<decltype(&CopyFileA)>(reimpl::Import::KERNEL32_CopyFileA)(input,target,FALSE)) {
                    Import_VN<decltype(&SetFileAttributesA)>(reimpl::Import::KERNEL32_SetFileAttributesA)(target,attributes);
                    if(!Import_VN<decltype(&DeleteFileA)>(reimpl::Import::KERNEL32_DeleteFileA)(target)) Show_Last_System_Error();
                    if(!Import_VN<decltype(&CopyFileA)>(reimpl::Import::KERNEL32_CopyFileA)(input,target,FALSE)) Show_Last_System_Error();
                }
            }
        }
    } while(Import_VN<decltype(&FindNextFileA)>(reimpl::Import::KERNEL32_FindNextFileA)(find,&data));
    if(Import_VN<decltype(&GetLastError)>(reimpl::Import::KERNEL32_GetLastError)()==ERROR_NO_MORE_FILES)
        Import_VN<decltype(&FindClose)>(reimpl::Import::KERNEL32_FindClose)(find);
    else Find_Error_VN();
}
REIMPL_REPLACE(0x1401be250,leaf::Copy_Newer_Files_Recursive_VN);
std::uint32_t Ensure_Runtime_Text_Data_VN(void* owner,const char* filename,const void* directory,std::uint8_t sort,std::uint8_t /*unused*/) {
    FileClass source(filename);
    if(!source.FileClass::Open(0,false)) return 0;
    const auto source_time=source.FileClass::Get_Date_Time();source.FileClass::Close();
    char stem[272];
    foundation::Split_Path(filename,nullptr,nullptr,stem,nullptr);
    game_stl::String output;game_stl::Construct_Empty(&output);
    auto* prefix=static_cast<const game_stl::String*>(directory);
    Append_String_VN(&output,prefix->c_str(),prefix->Size);
    Append_String_VN(&output,stem,std::strlen(stem));
    Append_String_VN(&output,"_",1);
    auto* language=localization::Names_As<game_stl::String>();
    Append_String_VN(&output,language->c_str(),language->Size);
    const char* extension=*reimpl::at<const char*>(0x140a13b60);
    Append_String_VN(&output,extension,std::strlen(extension));
    std::uint32_t result;
    {
        FileClass generated(*reinterpret_cast<std::string*>(&output));
        bool newer=false;
        if(generated.FileClass::Open(0,false)) {
            const auto generated_time=generated.FileClass::Get_Date_Time();generated.FileClass::Close();
            newer=static_cast<std::int64_t>(generated_time-source_time)>0;
        }
        result=newer?1:static_cast<std::uint32_t>((Build_Runtime_Text_Data_Files_VI(owner,filename,directory,sort)&0xff)!=0);
    }
    game_stl::Tidy(&output);
    return result;
}
REIMPL_REPLACE(0x1401f9c40,leaf::Ensure_Runtime_Text_Data_VN);
}

namespace {
// GameObject action eligibility fields read by 0x14039b480.
struct ActionObject {
    void** Vtable;
    std::uint8_t Pad8[0x50];
    std::int32_t OwnerId;
    std::uint8_t Pad5c[0x94];
    void* State;
    std::uint8_t Padf8[0x8];
    void* Special;
    std::uint8_t Pad108[0x10];
    void* Mode;
    std::uint8_t Pad120[0xf0];
    void* Crew;
    std::uint8_t Pad218[0x80];
    void* Type;
    std::uint8_t Pad2a0[0x10];
    void* Parent;
    std::uint8_t Pad2b8[0x7b];
    std::uint8_t HasHealth;
    std::uint8_t Pad334[0xe];
    std::uint8_t HasState;
    std::uint8_t Pad343[0x5];
    std::uint8_t Aggregate;
    std::uint8_t Pad349[0x2f];
    std::uint8_t HasAbilities;
    std::uint8_t Pad379[0xa];
    std::uint8_t HasCrew;
    std::uint8_t Pad384[0x6];
    std::uint8_t Disabled;
    std::uint8_t Pad38b[0x15];
    std::uint8_t Flags;
    std::uint8_t Pad3a1[0x6];
    std::uint8_t RequiresCrew;
    std::uint8_t Pad3a8[0x22];
    std::uint8_t Locked;
};
static_assert(offsetof(ActionObject,Vtable)==0x0);
static_assert(offsetof(ActionObject,OwnerId)==0x58);
static_assert(offsetof(ActionObject,State)==0xf0);
static_assert(offsetof(ActionObject,Special)==0x100);
static_assert(offsetof(ActionObject,Mode)==0x118);
static_assert(offsetof(ActionObject,Crew)==0x210);
static_assert(offsetof(ActionObject,Type)==0x298);
static_assert(offsetof(ActionObject,Parent)==0x2b0);
static_assert(offsetof(ActionObject,HasHealth)==0x333);
static_assert(offsetof(ActionObject,HasState)==0x342);
static_assert(offsetof(ActionObject,Aggregate)==0x348);
static_assert(offsetof(ActionObject,HasAbilities)==0x378);
static_assert(offsetof(ActionObject,HasCrew)==0x383);
static_assert(offsetof(ActionObject,Disabled)==0x38a);
static_assert(offsetof(ActionObject,Flags)==0x3a0);
static_assert(offsetof(ActionObject,RequiresCrew)==0x3a7);
static_assert(offsetof(ActionObject,Locked)==0x3ca);
struct CrewCount {std::uint8_t Pad00[8];std::int32_t Count;};
static_assert(offsetof(CrewCount,Count)==8);
struct ActionSpecial {std::uint8_t Pad00[8];std::uint8_t Ability[0x20];std::uint8_t Block;std::uint8_t Pad29[0x373];std::int32_t TargetId;std::int32_t Count;};
static_assert(offsetof(ActionSpecial,Ability)==8);static_assert(offsetof(ActionSpecial,Block)==0x28);
static_assert(offsetof(ActionSpecial,TargetId)==0x39c);static_assert(offsetof(ActionSpecial,Count)==0x3a0);
struct ActionType {std::uint8_t Pad00[0x8b];std::uint8_t Kind;};
static_assert(offsetof(ActionType,Kind)==0x8b);
struct ActionMode {std::uint8_t Pad00[0x50];std::int32_t Mode;};
static_assert(offsetof(ActionMode,Mode)==0x50);
struct ActionPlayer {std::uint8_t Pad00[0x44c];std::int32_t Limit;};
static_assert(offsetof(ActionPlayer,Limit)==0x44c);
}
namespace leaf {
bool Can_Perform_Object_Action_VN(void* object,std::int32_t action,std::uint8_t abilities,std::uint8_t state_check) {
    return Check_Object_Action_VN(object,action,abilities,state_check,nullptr);
}
bool Check_Object_Action_VN(void* object,std::int32_t action,std::uint8_t abilities,std::uint8_t state_check,Action_Veto_VN* veto) {
    auto deny=[&](const char* reason) {
        if(veto) *veto={object,reason};
        return false;
    };
    auto* self=static_cast<ActionObject*>(object);
    if(static_cast<std::uint32_t>(action)-1>0x4b) return deny("invalid");
    if(state_check && self->State && ::leaf::Ratio_104_Below_Limit_Entry(self->State)) return deny("state104");
    if(self->State && ::leaf::Ratio_110_At_Most_Limit_Entry(self->State) &&
       engine::ability::Flag2c(engine::ability::Table_As<void>(),action)) return deny("state110");
    if(self->RequiresCrew) {
        auto* owner=self;
        if(self->HasCrew==0xff) {
            owner=static_cast<ActionObject*>(self->Parent);
            if(!owner || owner->HasCrew==0xff) return deny("crew_parent");
        }
        if(!owner->Crew || static_cast<CrewCount*>(owner->Crew)->Count==0) return deny("crew_count");
    }
    auto* special=static_cast<ActionSpecial*>(self->Special);
    if(special && special->Block) return deny("special");
    if(self->Disabled!=0xff) return deny("disabled");
    if(abilities && self->HasAbilities!=0xff) {
        void* behavior=Query_Interface_VN(object,0x46);
        if(behavior && !Slot_Value_Nonpositive(behavior,action) && Slot_Flag_Clear_Or_Value_Ordered(behavior,action)) return deny("cooldown");
    }
    if(self->Aggregate!=0xff) {
        void* members=Query_Interface_VN(object,0x16);
        for(std::int32_t i=0;i<collision::Interface_Member_Count(members);++i) {
            void* child=collision::Interface_Member_At(members,i);
            if(child && !Check_Object_Action_VN(child,action,1,1,veto)) return false;
        }
    }
    if(self->HasHealth!=0xff) {
        void* health=Query_Interface_VN(object,1);
        // signature from call site 0x14039b634: rcx health, rdx only vtable scratch;
        // AL is tested. Slot 86 is an eligibility veto.
        using Veto=bool(*)(void*);
        if(health && reinterpret_cast<Veto>((*static_cast<void***>(health))[0x2b0/8])(health)) return deny("health");
    }
    auto hardpoints=[&](std::uint32_t kind) {return gameobject::Count_Eligible_Hard_Points_Of_Kind(reinterpret_cast<GameObjectClass*>(object),kind);};
    auto state_zero=[](void* behavior) {return tiny::Dword_Field_Equals<0x3c,0>(behavior);};
    // Jump table at 0x14039b8c8, byte case map 0x14039b904 decoded from image.
    switch(action) {
    case 1: {
        void* behavior=Query_Interface_VN(object,0x45);
        if(behavior && state_zero(behavior)) return false;
        if(self->HasState==0xff) return false;
        behavior=Query_Interface_VN(object,0x10);if(!behavior) return false;
        if(self->State && (leaf::Ratio_108_Below_Limit(self->State) || Ratio_100_Below_Limit(self->State))) return false;
        return reimpl::original<bool(*)(void*,const void*)>(0x140549460)(behavior,object);
    }
    case 3:return self->Locked==0;
    case 6:return !GameObject_Has_Active_Locomotion_PF(object);
    case 0x12:case 0x13:case 0x17:case 0x18:case 0x19:case 0x4a:return self->RequiresCrew!=1;
    case 0x1e:if(hardpoints(4)==0) return false;[[fallthrough]];
    case 0x1f:case 0x22:case 0x37:return (self->Flags&0x10)==0;
    case 0x26: {
        void* behavior=Query_Interface_VN(object,0x1c);if(!behavior) return false;
        bool level=reimpl::original<bool(*)(void*)>(0x14058f840)(behavior);
        bool zero=state_zero(behavior);return !zero && !level;
    }
    case 0x2f: {
        auto* manager=*engine::modes::Manager_Field<ObjectManager*,0x38>();if(!manager) return false;
        // signature from call site 0x14039b765: rcx manager, edx OwnerId, rax player.
        using Lookup=void*(*)(void*,std::int32_t);
        void* player=reinterpret_cast<Lookup>(manager->Vtable[0x220/8])(manager,self->OwnerId);
        if(!player) return false;
        if(static_cast<ActionType*>(self->Type)->Kind!=1) return true;
        return engine::calculation::Player_Eligibility(player)!=0;
    }
    case 0x34:return !special || !Any_Special_Ability_Accepts_MC(special->Ability);
    case 0x3a:case 0x46:return hardpoints(10)!=0;
    case 0x40: {
        auto* player=static_cast<ActionPlayer*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),self->OwnerId));
        return !player || player->Limit<*engine::config::Game_Constants_Field<std::int32_t,0x12138>();
    }
    case 0x48:return !(0.0f>=Clamped_Ratio_Of_Child_Value_Entry(object)); // COMISS also accepts unordered
    case 0x49: {
        if(!special) return true;if(special->Count>0) return false;if(special->TargetId==0x3fffff) return true;
        auto* manager=*engine::modes::Manager_Field<ObjectManager*,0x38>();
        auto* target=static_cast<ActionObject*>(::collision::Find_Object_By_Id(manager->Registry,static_cast<std::uint32_t>(special->TargetId)));
        return !target || (target->Flags&0x42)!=0;
    }
    case 0x4b:return self->Mode && static_cast<ActionMode*>(self->Mode)->Mode==4 && hardpoints(3)!=0;
    default:return true;
    }
}
REIMPL_REPLACE(0x14039b480,leaf::Can_Perform_Object_Action_VN);
}

namespace {
struct StoryRewardEvent {
    void** Vtable;std::uint8_t Pad08[0x10];game_stl::String Name;
    std::uint8_t Pad38[4];std::uint32_t Reward;std::uint8_t Pad40[0x10];
    game_stl::String Parameter1;game_stl::String Parameter2;
};
static_assert(offsetof(StoryRewardEvent,Vtable)==0);static_assert(offsetof(StoryRewardEvent,Name)==0x18);
static_assert(offsetof(StoryRewardEvent,Reward)==0x3c);static_assert(offsetof(StoryRewardEvent,Parameter1)==0x50);
static_assert(offsetof(StoryRewardEvent,Parameter2)==0x70);
struct StoryObjectType {std::uint8_t Pad00[0xf8];game_stl::String Name;};
static_assert(offsetof(StoryObjectType,Name)==0xf8);
struct StoryObject {std::uint8_t Pad00[0x298];StoryObjectType* Type;};
static_assert(offsetof(StoryObject,Type)==0x298);
struct RandomStory {
    std::uint8_t Pad00[0x10];DynamicVectorClass<game_stl::String>* Rewards;
    std::uint8_t Pad18[0x10];DynamicVectorClass<game_stl::String>* UniqueParameters;
    DynamicVectorClass<game_stl::String>* Parameters;std::uint8_t Pad38[8];
    StoryObject** Objects;std::int32_t ObjectCount;std::uint8_t Pad4c[0x4c];
    std::uint8_t* Used;game_stl::String Text;std::uint8_t Padc0[8];const char* Image;const char* Title;
};
static_assert(offsetof(RandomStory,Rewards)==0x10);static_assert(offsetof(RandomStory,UniqueParameters)==0x28);
static_assert(offsetof(RandomStory,Parameters)==0x30);static_assert(offsetof(RandomStory,Objects)==0x40);
static_assert(offsetof(RandomStory,ObjectCount)==0x48);static_assert(offsetof(RandomStory,Used)==0x98);
static_assert(offsetof(RandomStory,Text)==0xa0);static_assert(offsetof(RandomStory,Image)==0xc8);static_assert(offsetof(RandomStory,Title)==0xd0);
std::int32_t Story_Random_VN(std::int32_t maximum) {return foundation::random_integer(foundation::Free_Random_State_Field<std::uint32_t>(),0,maximum);}
void Copy_String_VN(game_stl::String& destination,const game_stl::String& source) {
    if(&destination!=&source) Assign_String_VN(&destination,source.c_str(),source.Size);
}
}
namespace leaf {
void* Create_Random_Story_Reward_VN(void* object,std::int32_t trigger,std::uint8_t exclude_unique) {
    auto* story=static_cast<RandomStory*>(object);
    auto* event=static_cast<StoryRewardEvent*>(Create_Story_Event_QH(0x22));
    char name_buffer[32];Format_Narrow_Unbounded_Flagged_IY(name_buffer,"RANDOM_TRIGGER_%d",trigger);
    game_stl::String name;game_stl::Construct_Empty(&name);Assign_String_VN(&name,name_buffer,std::strlen(name_buffer));
    Copy_String_VN(event->Name,name);Debug_Printf("___________ Event %s, Type STORY_TRIGGER\012",event->Name.c_str());
    Add_Random_Trigger_Prerequisite_UX(object,event,trigger);
    std::int32_t choice;std::uint32_t kind;
    do {
        choice=Story_Random_VN(story->Rewards->ActiveCount-1);
        kind=leaf_h::Hashed_Name_Value(story->Rewards->Vector[choice].c_str());
    } while(exclude_unique && kind==1);
    if(kind==0) Debug_Printf("Warning!  Random story reward %s is unknown!\012",story->Rewards->Vector[choice].c_str());
    else {
        event->Reward=kind;
        if(kind==1) {
            std::int32_t i=0;while(i<story->UniqueParameters->ActiveCount && story->Used[i]) ++i;
            if(i>=story->UniqueParameters->ActiveCount) {
                // Scalar deleting destructor: slot 0, flags 1 (0x1404be7be).
                using Destroy=void*(*)(void*,std::uint32_t);
                reinterpret_cast<Destroy>(event->Vtable[0])(event,1);
                void* replacement=Create_Random_Story_Reward_VN(object,trigger,1);
                game_stl::Tidy(&name);return replacement;
            }
            Debug_Printf("\011\011\011Reward type %s, ",story->Rewards->Vector[choice].c_str());
            do {choice=Story_Random_VN(story->UniqueParameters->ActiveCount-1);} while(story->Used[choice]);
            story->Used[choice]=1;
            Copy_String_VN(event->Parameter1,story->UniqueParameters->Vector[choice]);
            Debug_Printf("Param1 %s\012",story->UniqueParameters->Vector[choice].c_str());
        } else if(kind==2) {
            Debug_Printf("\011\011\011Reward type %s, ",story->Rewards->Vector[choice].c_str());
            choice=Story_Random_VN(story->Parameters->ActiveCount-1);
            Copy_String_VN(event->Parameter1,story->Parameters->Vector[choice]);
            Debug_Printf("Param1 %s, ",story->Parameters->Vector[choice].c_str());
            choice=Story_Random_VN(story->ObjectCount-1);
            auto* target=story->Objects[choice];Copy_String_VN(event->Parameter2,target->Type->Name);
            Debug_Printf("Param2 %s\012",target->Type->Name.c_str());
        } else if(kind==4) {
            Debug_Printf("\011\011\011Reward type %s, ",story->Rewards->Vector[choice].c_str());
            char number[16];Format_Narrow_Unbounded_Flagged_IY(number,"%d",static_cast<std::int32_t>(static_cast<std::uint32_t>(trigger)*10000));
            game_stl::String parameter;game_stl::Construct_Empty(&parameter);Assign_String_VN(&parameter,number,std::strlen(number));
            Copy_String_VN(event->Parameter1,parameter);Debug_Printf("Param1 %s\012",number);game_stl::Tidy(&parameter);
        } else Debug_Printf("Warning!  Random story reward %s unsupported!\012",story->Rewards->Vector[choice].c_str());
    }
    char buffer[64];
    Format_Narrow_Unbounded_Flagged_IY(buffer,"[CHAPTER %d]\012",trigger);Append_String_VN(&story->Text,buffer,std::strlen(buffer));
    Format_Narrow_Unbounded_Flagged_IY(buffer,"TITLE %s\012",story->Title);Append_String_VN(&story->Text,buffer,std::strlen(buffer));
    Format_Narrow_Unbounded_Flagged_IY(buffer,"IMAGE %s\012",story->Image);Append_String_VN(&story->Text,buffer,std::strlen(buffer));
    Format_Narrow_Unbounded_Flagged_IY(buffer,"TEXT %s\012",story->Title);Append_String_VN(&story->Text,buffer,std::strlen(buffer));
    game_stl::Tidy(&name);return event;
}
REIMPL_REPLACE(0x1404be420,leaf::Create_Random_Story_Reward_VN);
}

namespace {
struct GuiPlacement {std::uint8_t Pad00[8];std::int32_t Index;std::uint8_t Pad0c[0x26];std::uint8_t Fixed;std::uint8_t Compact;};
static_assert(offsetof(GuiPlacement,Index)==8);static_assert(offsetof(GuiPlacement,Fixed)==0x32);static_assert(offsetof(GuiPlacement,Compact)==0x33);
struct GuiObject {std::uint8_t Pad00[0x50];std::uint32_t Id;std::uint8_t Pad54[0x15c];GuiPlacement* Placement;};
static_assert(offsetof(GuiObject,Id)==0x50);static_assert(offsetof(GuiObject,Placement)==0x1b0);
struct GuiTreeNode {
    GuiTreeNode* Left;GuiTreeNode* Parent;GuiTreeNode* Right;std::uint8_t Color,Nil,Pad1a[0xe];GuiObject* Object;
};
static_assert(offsetof(GuiTreeNode,Left)==0);static_assert(offsetof(GuiTreeNode,Parent)==8);
static_assert(offsetof(GuiTreeNode,Right)==0x10);static_assert(offsetof(GuiTreeNode,Nil)==0x19);static_assert(offsetof(GuiTreeNode,Object)==0x28);
struct GuiGridCell {std::uint8_t Pad00[0x10];GuiGridCell* Below;std::uint8_t Pad18[8];GuiGridCell* Right;std::uint8_t Pad28[0x80];std::int32_t Index;};
static_assert(offsetof(GuiGridCell,Below)==0x10);static_assert(offsetof(GuiGridCell,Right)==0x20);static_assert(offsetof(GuiGridCell,Index)==0xa8);
GuiTreeNode* Next_Gui_Node_VN(GuiTreeNode* node) {
    if(!node->Right->Nil) {node=node->Right;while(!node->Left->Nil) node=node->Left;return node;}
    auto* parent=node->Parent;while(!parent->Nil && node==parent->Right) {node=parent;parent=parent->Parent;}return parent;
}

}
namespace leaf {
void Assign_GUI_Grid_Recursive_VN(void* owner,void* tree,void* objects,std::int32_t count,std::int32_t origin,std::int32_t pass) {
    std::uint64_t slots[128];std::memset(slots,0,sizeof slots);
    if (count>128) count=128;
    foundation::OwnedTrivialVector<GuiObject*> pending;
    auto head=[&]() {return *static_cast<GuiTreeNode**>(tree);};
    auto* all=static_cast<DynamicVectorClass<GuiObject*>*>(objects);
    const auto compact=static_cast<std::uint8_t>(pass<2);
    for(auto* node=head()->Left;node!=head();node=Next_Gui_Node_VN(node)) {
        GuiObject* object=node->Object;
        std::int32_t index=-1;
        if(object->Placement) {index=object->Placement->Index;object->Placement->Compact=compact;}
        if(index==*engine::config::Game_Constants_Field<std::int32_t,0x120b0>()) continue;
        if(index>=0 && index<count) {
            if(Place_Grid_Texture_KY(owner,object,slots,index,origin,compact)) continue;
            if(slots[index]>=2) {
                void* occupied=Tail_To_1403973b0_If_Nonnull(owner,reinterpret_cast<void*>(slots[index]));
                void* current=Tail_To_1403973b0_If_Nonnull(owner,object);
                if(current==occupied) continue;
            }
            Dispatch_GUI_Index_AD(object,-1);
        }
        pending.Append(object);
    }
    for(std::int32_t n=0;n<pending.Count();++n) {
        GuiObject* object=pending[n];
        bool assigned=false;
        for(std::int32_t index=0;index<count;++index) {
            if(slots[index]<2) continue;
            void* occupied=Tail_To_1403973b0_If_Nonnull(owner,reinterpret_cast<void*>(slots[index]));
            void* current=Tail_To_1403973b0_If_Nonnull(owner,object);
            if(current==occupied) {
                Dispatch_GUI_Index_AD(object,index);assigned=true;break;
            }
        }
        if(assigned) continue;
        for(std::int32_t index=0;index<count;++index) {
            if(!Place_Grid_Texture_KY(owner,object,slots,index,origin,compact)) continue;
            Dispatch_GUI_Index_AD(object,index);
            if(index!=-1) {
                void* family=Tail_To_1403973b0_If_Nonnull(owner,object);
                for(std::int32_t i=0;i<all->ActiveCount;++i) {
                    GuiObject* other=all->Vector[i];
                    if(other==object || Tail_To_1403973b0_If_Nonnull(owner,other)!=family) continue;
                    if(other->Placement) {
                        const auto previous=other->Placement->Index;
                        if(previous>=0 && previous<128 && previous<Owned_Named_Category_Count(origin)) {
                            auto wide=Large_Texture_Width_KR(owner,other);
                            auto tall=Large_Texture_Height_KR(owner,other);
                            slots[previous]=0;
                            if(wide || tall) {
                                auto* cell=reinterpret_cast<GuiGridCell*>(leaf_c::Global_Table72_Value(origin+previous));
                                if(cell) {
                                    auto* right=cell->Right;auto* below=cell->Below;auto* diagonal=right?right->Below:nullptr;
                                    auto clear=[&](GuiGridCell* adjacent) {
                                        if (!adjacent) return;
                                        const auto at=static_cast<std::uint32_t>(adjacent->Index)-static_cast<std::uint32_t>(origin);
                                        if (at<128 && slots[at]==1) slots[at]=0;
                                    };
                                    if(wide) clear(right);if(tall) clear(below);if(wide && tall) clear(diagonal);
                                }
                            }
                        }
                    }
                    Dispatch_GUI_Index_AD(other,index);
                }
            }
            assigned=true;break;
        }
        if(!assigned && pass<3) {
            for(auto* node=head()->Left;node!=head();node=Next_Gui_Node_VN(node)) {
                GuiObject* other=node->Object;
                if(!other->Placement || !other->Placement->Fixed) {
                    Dispatch_GUI_Index_AD(other,-1);
                }
            }
            Assign_GUI_Grid_Recursive_VN(owner,tree,objects,count,origin,pass+1);break;
        }
    }
}
REIMPL_REPLACE(0x1403cc040,leaf::Assign_GUI_Grid_Recursive_VN);
}
