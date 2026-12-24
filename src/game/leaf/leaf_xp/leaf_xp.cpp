#include "game/ai/category_scratch.hpp"
#include "game/render/model_link.hpp"
#include "game/net/broadcaster.hpp"
#include "game/ai/personality_manager.hpp"
#include "game/xml/document.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/config/game_constants.hpp"
#include <string>
std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
#include "game/foundation/bitfield_enums.hpp"
#include "game/lua/script/player_wrapper.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/scanning.hpp"
#include "game/render/dynamic_terrain_track.hpp"
#include "game/render/terrain_water_effects.hpp"
#include "game/render/render_references.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include "game/leaf/leaf_xm/leaf_api_xm.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_no/leaf_api_no.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_fu/leaf_api_fu.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_lq/leaf_api_lq.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/foundation/hash_map_layout.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_uy/leaf_api_uy.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include <windows.h>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_xp/leaf_api_xp.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_vq/leaf_api_vq.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include <intrin.h>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <string>

// These originals deliberately copy or return unwritten stack values. Keep
// those locals uninitialized, per CODEX_READY's 2026-10-29 ruling.
#pragma warning(disable: 4700 4701)
namespace {
using U64 = std::uint64_t;
struct Name_Node_XP { Name_Node_XP* Next; Name_Node_XP* Previous; game_stl::String Key; U64 Value; };
static_assert(offsetof(Name_Node_XP, Value)==0x30);
struct Name_Map_XP { U64 Hasher; Name_Node_XP* Head; std::uint8_t Rest[0x30]; };
static_assert(offsetof(Name_Map_XP, Head)==8);
struct Enum_Converter_XP { std::uint8_t Pad[0x48]; Name_Map_XP Names; };
static_assert(offsetof(Enum_Converter_XP, Names)==0x48);
struct Lookup_XP { Name_Node_XP* Next; Name_Node_XP* Found; };
Name_Node_XP* Find_Enum_XP(Enum_Converter_XP* self,const game_stl::String* name) {
    auto* trimmed=leaf::Trim_Text_TLS_UT(name->c_str());
    auto* key=leaf::Uppercase_Thread_String_UB(trimmed);
    auto hash=Name_Hash_Schrage(reinterpret_cast<U64>(&self->Names),static_cast<const std::string*>(key));
    Lookup_XP result;
    auto* found=static_cast<Lookup_XP*>(leaf::Find_String_Hash_Position_KO(&self->Names,&result,key,static_cast<U64>(hash)))->Found;
    return found?found:self->Names.Head;
}
// List record fields established by 0x1404d34d0..0x1404d34ef.
struct Reference_Node_XP { Reference_Node_XP* Next; std::uint8_t Pad[0x10]; void* Object; U64 Other; std::int32_t Index; std::uint32_t Unwritten; U64 Tail; };
static_assert(offsetof(Reference_Node_XP,Object)==0x18);
static_assert(offsetof(Reference_Node_XP,Other)==0x20);
static_assert(offsetof(Reference_Node_XP,Index)==0x28);
static_assert(offsetof(Reference_Node_XP,Unwritten)==0x2c);
static_assert(offsetof(Reference_Node_XP,Tail)==0x30);
struct Reference_List_XP { std::uint8_t Pad[0xe8]; Reference_Node_XP* Head; };
static_assert(offsetof(Reference_List_XP,Head)==0xe8);
struct Position_XP { float X,Y,Z; };
static_assert(offsetof(Position_XP,X)==0); static_assert(offsetof(Position_XP,Y)==4); static_assert(offsetof(Position_XP,Z)==8); 
struct Text_Draw_XP { std::uint8_t Pad0[1]; std::uint8_t Enabled; std::uint8_t Pad1[0x16]; game_stl::Vector<game_stl::WString> Lines; game_stl::Vector<void*> Children; game_stl::WString Text; std::uint8_t Pad2[0x1c]; std::uint8_t Cursor; std::uint8_t Pad3[3]; std::uint32_t Unwritten; std::int32_t LastTick; std::int32_t Interval; std::uint8_t Pad4[4]; std::uint32_t LineCount; };
static_assert(offsetof(Text_Draw_XP,Enabled)==1);
static_assert(offsetof(Text_Draw_XP,Lines)==0x18);
static_assert(offsetof(Text_Draw_XP,Children)==0x30);
static_assert(offsetof(Text_Draw_XP,Text)==0x48);
static_assert(offsetof(Text_Draw_XP,Cursor)==0x84);
static_assert(offsetof(Text_Draw_XP,Unwritten)==0x88);
static_assert(offsetof(Text_Draw_XP,LastTick)==0x8c);
static_assert(offsetof(Text_Draw_XP,Interval)==0x90);
static_assert(offsetof(Text_Draw_XP,LineCount)==0x98);
struct Weighted_Mask_XP { std::int64_t Mask; float Weight; std::uint32_t Padding; };
static_assert(sizeof(Weighted_Mask_XP)==0x10);
struct Mask_Owner_XP { std::uint8_t Pad[0x1a98]; void** First; void** Last; };
static_assert(offsetof(Mask_Owner_XP,First)==0x1a98);
static_assert(offsetof(Mask_Owner_XP,Last)==0x1aa0);
// Ribbon points are 0x2c-byte records, including unwritten attributes.
struct Ribbon_Point_XP { Position_XP Position; std::int32_t Sections; std::uint8_t Attributes[0x18]; std::uint32_t EndFlag; };
static_assert(sizeof(Ribbon_Point_XP)==0x2c);
static_assert(offsetof(Ribbon_Point_XP,Sections)==0xc);
static_assert(offsetof(Ribbon_Point_XP,EndFlag)==0x28);
struct Section_XP { std::uint8_t Data[0x18]; };
struct Ribbon_XP { std::uint8_t Pad0[0x50]; void* Resource; std::uint8_t Pad1[8]; float Spacing; std::uint8_t Pad2[0x10]; float Length; std::uint8_t Pad3[0x20]; game_stl::Vector<Ribbon_Point_XP> Points; game_stl::Vector<std::uint32_t> A; game_stl::Vector<std::uint32_t> B; game_stl::Vector<std::uint8_t> C; game_stl::Vector<Section_XP> Sections; };
static_assert(offsetof(Ribbon_XP,Resource)==0x50);
static_assert(offsetof(Ribbon_XP,Spacing)==0x60);
static_assert(offsetof(Ribbon_XP,Length)==0x74);
static_assert(offsetof(Ribbon_XP,Points)==0x98);
static_assert(offsetof(Ribbon_XP,A)==0xb0);
static_assert(offsetof(Ribbon_XP,B)==0xc8);
static_assert(offsetof(Ribbon_XP,C)==0xe0);
static_assert(offsetof(Ribbon_XP,Sections)==0xf8);
}
// PlayerWrapper and LuaMemberFunctionWrapper<PlayerWrapper>, RTTI checked.
struct Player_Wrapper_XP { std::uint8_t Base[0x28]; void* Player; void* Script; };
static_assert(offsetof(Player_Wrapper_XP,Player)==0x28);
static_assert(offsetof(Player_Wrapper_XP,Script)==0x30);
struct Member_Wrapper_XP { std::uint8_t Base[0x28]; void* Method; std::int32_t Adjustment; std::uint32_t Padding; void* Owner; std::uint8_t Flag; std::uint8_t Tail[7]; };
static_assert(offsetof(Member_Wrapper_XP,Method)==0x28);
static_assert(offsetof(Member_Wrapper_XP,Adjustment)==0x30);
static_assert(offsetof(Member_Wrapper_XP,Padding)==0x34);
static_assert(offsetof(Member_Wrapper_XP,Owner)==0x38);
static_assert(offsetof(Member_Wrapper_XP,Flag)==0x40);
static_assert(sizeof(Member_Wrapper_XP)==0x48);

namespace {
struct Line_Holder_XP { void* Line; void* Scene; void* Model; std::uint8_t Attached; std::uint8_t Pad[7]; };
static_assert(offsetof(Line_Holder_XP,Line)==0);
static_assert(offsetof(Line_Holder_XP,Scene)==8);
static_assert(offsetof(Line_Holder_XP,Model)==0x10);
static_assert(offsetof(Line_Holder_XP,Attached)==0x18);
struct Line_Record_XP { Line_Holder_XP* Holder; std::uint32_t Id; std::uint32_t Padding; };
static_assert(sizeof(Line_Record_XP)==0x10);
struct Line_Owner_XP { std::uint8_t Pad[0x338]; game_stl::Vector<Line_Record_XP> Lines; };
static_assert(offsetof(Line_Owner_XP,Lines)==0x338);
struct Line_Endpoint_XP { std::uint8_t Pad0[0x50]; std::uint32_t Id; std::uint8_t Pad1[0x24]; Position_XP Position; std::uint8_t Pad2[0x34]; Line_Owner_XP* Owner; };
static_assert(offsetof(Line_Endpoint_XP,Id)==0x50);
static_assert(offsetof(Line_Endpoint_XP,Position)==0x78);
static_assert(offsetof(Line_Endpoint_XP,Owner)==0xb8);
struct Xml_Parser_XP { void* Selected; void* Root; game_stl::String Filename; void* Buffer; void* Cursor; void* End; std::uint32_t Line,Column; std::uint8_t Flag; };
static_assert(offsetof(Xml_Parser_XP,Selected)==0);
static_assert(offsetof(Xml_Parser_XP,Root)==8);
static_assert(offsetof(Xml_Parser_XP,Filename)==0x10);
static_assert(offsetof(Xml_Parser_XP,Buffer)==0x30);
static_assert(sizeof(Xml_Parser_XP)==0x58);
struct Personality_Registry_XP { std::uint8_t Pad[8]; Name_Map_XP Names; };
static_assert(offsetof(Personality_Registry_XP,Names)==8);
struct Personality_Record_XP { game_stl::String Name; void* Personality; };
static_assert(offsetof(Personality_Record_XP,Personality)==0x20);
void Init_Xml_XP(Xml_Parser_XP& parser) { parser.Selected=nullptr; parser.Root=nullptr; game_stl::Construct_Empty(&parser.Filename); parser.Buffer=nullptr; }
void Tidy_Xml_XP(Xml_Parser_XP& parser) {
    if(parser.Root) leaf::Delete_XML_Node_VN(parser.Root,1);
    if(parser.Buffer) reimpl::call<void>(0x140769c94,parser.Buffer,std::uint64_t{0});
    if(parser.Filename.Capacity>=16) game_stl::Deallocate_Bytes(parser.Filename.Pointer,parser.Filename.Capacity+1);
}
}

namespace {
// DynamicBitfieldConversionClass<GameObjectPropertiesType>, RTTI 1408730b8.
struct Bitfield_Converter_XP { void* Vtable; foundation::HashMapLayout<U64,game_stl::String> Values; foundation::HashMapLayout<game_stl::String,U64> Names; U64 Mask; };
static_assert(offsetof(Bitfield_Converter_XP,Values)==8);
static_assert(offsetof(Bitfield_Converter_XP,Names)==0x48);
static_assert(offsetof(Bitfield_Converter_XP,Mask)==0x88);
static_assert(sizeof(Bitfield_Converter_XP)==0x90);
}

namespace {
struct Float4_XP { float X,Y,Z,W; };
static_assert(offsetof(Float4_XP,X)==0); static_assert(offsetof(Float4_XP,Y)==4); static_assert(offsetof(Float4_XP,Z)==8); static_assert(offsetof(Float4_XP,W)==12); 
struct Water_Settings_XP { std::uint8_t Pad0[0x208]; void* BaseTexture; void* BumpTexture; std::uint8_t Pad1[0x68]; Float4_XP Rows; Float4_XP Transform; Float4_XP Color; std::uint8_t Pad2[0x10]; float Reflectivity; float Alpha; float ReflectionDistortion; float RefractionDistortion; std::uint8_t Pad3[0x10]; float Time; };
static_assert(offsetof(Water_Settings_XP,BaseTexture)==0x208);
static_assert(offsetof(Water_Settings_XP,BumpTexture)==0x210);
static_assert(offsetof(Water_Settings_XP,Rows)==0x280);
static_assert(offsetof(Water_Settings_XP,Transform)==0x290);
static_assert(offsetof(Water_Settings_XP,Color)==0x2a0);
static_assert(offsetof(Water_Settings_XP,Reflectivity)==0x2c0);
static_assert(offsetof(Water_Settings_XP,Alpha)==0x2c4);
static_assert(offsetof(Water_Settings_XP,ReflectionDistortion)==0x2c8);
static_assert(offsetof(Water_Settings_XP,RefractionDistortion)==0x2cc);
static_assert(offsetof(Water_Settings_XP,Time)==0x2e0);
struct Water_Effect_XP { void* Vtable; Water_Settings_XP* Settings; std::uint8_t Pad0[0x50]; void* Effect; std::uint8_t Pad1[4]; std::int32_t ReflectionSlot,RefractionSlot,BaseSlot,SecondBaseSlot,BumpSlot; std::uint8_t Pad2[8]; void* BaseTexture; };
static_assert(offsetof(Water_Effect_XP,Settings)==8);
static_assert(offsetof(Water_Effect_XP,Effect)==0x60);
static_assert(offsetof(Water_Effect_XP,ReflectionSlot)==0x6c);
static_assert(offsetof(Water_Effect_XP,RefractionSlot)==0x70);
static_assert(offsetof(Water_Effect_XP,BaseSlot)==0x74);
static_assert(offsetof(Water_Effect_XP,SecondBaseSlot)==0x78);
static_assert(offsetof(Water_Effect_XP,BumpSlot)==0x7c);
static_assert(offsetof(Water_Effect_XP,BaseTexture)==0x88);
}

namespace {
struct Game_Entry_XP {
    game_stl::WString Name,Address,EmptyA;
    U64 Identifier,Unwritten68;
    std::uint32_t Disabled,Padding74;
    game_stl::WString Description,EmptyB;
    std::uint32_t UnwrittenB8,Index,ValueC0,ValueC4,Count,ValueCC,UnwrittenD0,PaddingD4;
    game_stl::WString EmptyC;
    std::uint32_t UnwrittenF8,UnwrittenFC;
    std::uint8_t HasAddress,Unwritten101,Padding102[6];
};
static_assert(sizeof(Game_Entry_XP)==0x108);
static_assert(offsetof(Game_Entry_XP,Name)==0);
static_assert(offsetof(Game_Entry_XP,Address)==0x20);
static_assert(offsetof(Game_Entry_XP,EmptyA)==0x40);
static_assert(offsetof(Game_Entry_XP,Identifier)==0x60);
static_assert(offsetof(Game_Entry_XP,Disabled)==0x70);
static_assert(offsetof(Game_Entry_XP,Description)==0x78);
static_assert(offsetof(Game_Entry_XP,EmptyB)==0x98);
static_assert(offsetof(Game_Entry_XP,Index)==0xbc);
static_assert(offsetof(Game_Entry_XP,ValueC0)==0xc0);
static_assert(offsetof(Game_Entry_XP,ValueC4)==0xc4);
static_assert(offsetof(Game_Entry_XP,Count)==0xc8);
static_assert(offsetof(Game_Entry_XP,ValueCC)==0xcc);
static_assert(offsetof(Game_Entry_XP,EmptyC)==0xd8);
static_assert(offsetof(Game_Entry_XP,HasAddress)==0x100);
struct Session_Entry_XP {
    std::uint8_t Pad0[0x20]; game_stl::WString Name,Address;
    std::uint8_t Pad1[0x10]; std::uint32_t Identifier;
    std::uint8_t Pad2[0x44]; std::int32_t Kind; std::uint8_t Enabled;
    std::uint8_t Pad3[0xb]; game_stl::WString Description;
    std::uint8_t Pad4[0x20]; std::uint32_t Value108,Value10C,Value110;
    std::int32_t Index; std::uint8_t Pad5[0xc0];
};
static_assert(sizeof(Session_Entry_XP)==0x1d8);
static_assert(offsetof(Session_Entry_XP,Name)==0x20);
static_assert(offsetof(Session_Entry_XP,Address)==0x40);
static_assert(offsetof(Session_Entry_XP,Identifier)==0x70);
static_assert(offsetof(Session_Entry_XP,Kind)==0xb8);
static_assert(offsetof(Session_Entry_XP,Enabled)==0xbc);
static_assert(offsetof(Session_Entry_XP,Description)==0xc8);
static_assert(offsetof(Session_Entry_XP,Value108)==0x108);
static_assert(offsetof(Session_Entry_XP,Value10C)==0x10c);
static_assert(offsetof(Session_Entry_XP,Value110)==0x110);
static_assert(offsetof(Session_Entry_XP,Index)==0x114);
struct Entry_Vector_XP { void* Vtable; Game_Entry_XP* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Entry_Vector_XP,Data)==8);
static_assert(offsetof(Entry_Vector_XP,Count)==0x10);
static_assert(offsetof(Entry_Vector_XP,Capacity)==0x14);
struct Sessions_XP { Session_Entry_XP* Data; std::int32_t Count; };
static_assert(offsetof(Sessions_XP,Data)==0);
static_assert(offsetof(Sessions_XP,Count)==8);
void Empty_Wide_XP(game_stl::WString& text) { text.Pointer=nullptr; text.Size=0; text.Capacity=7; }
void Assign_Wide_XP(game_stl::WString& dst,const game_stl::WString& src) { if(&dst!=&src) leaf::Assign_Wide_Text_TC(&dst,src.c_str(),src.Size); }
}

namespace leaf {
U64 Lookup_Category_XP(void* object,const void* name) {
    auto* self=static_cast<Enum_Converter_XP*>(object);
    auto* node=Find_Enum_XP(self,static_cast<const game_stl::String*>(name));
    if(node!=self->Names.Head) return node->Value;
    U64 unwritten; return unwritten;
}
REIMPL_REPLACE(0x14046e870,leaf::Lookup_Category_XP);
bool Try_Lookup_Category_XP(void* object,const void* name,U64* output) {
    auto* self=static_cast<Enum_Converter_XP*>(object);
    auto* node=Find_Enum_XP(self,static_cast<const game_stl::String*>(name));
    U64 value; const bool found=node!=self->Names.Head;
    if(found) value=node->Value;
    *output=value; return found;
}
REIMPL_REPLACE(0x14046e9d0,leaf::Try_Lookup_Category_XP);
void Clear_Object_References_XP(void* object,void* target) {
    auto* self=static_cast<Reference_List_XP*>(object);
    if(!target) return;
    for(auto* node=self->Head->Next;node!=self->Head;node=node->Next) {
        if(node->Object==target) {
            node->Object=nullptr; node->Other=0; node->Index=-1;
            std::uint32_t unwritten; node->Unwritten=unwritten; node->Tail=0;
        }
    }
}
REIMPL_REPLACE(0x1404d34b0,leaf::Clear_Object_References_XP);
void Update_Text_Draw_XP(void* object) {
    auto* self=static_cast<Text_Draw_XP*>(object);
    for(auto** child=self->Children.First;child!=self->Children.Last;++child) {
        // Signature from call site 0x14007d7cd: only rcx is defined.
        using Update=void(*)(void*); (*reinterpret_cast<Update**>(*child))[2](*child);
    }
    if(!self->Enabled) return;
    std::int32_t remaining=self->Interval;
    if(self->LastTick!=-1) {
        const auto elapsed=static_cast<std::int32_t>(reimpl::original<std::uint32_t(*)()>(0x1402164b0)()-static_cast<std::uint32_t>(self->LastTick));
        remaining=elapsed>=self->Interval?0:static_cast<std::int32_t>(static_cast<std::uint32_t>(self->Interval)-static_cast<std::uint32_t>(elapsed));
    }
    if(!remaining) {
        Set_Text_Cursor_UP(self,static_cast<std::uint8_t>(self->Cursor==0));
        const auto tick=reimpl::original<std::int32_t(*)()>(0x1402164b0)();
        std::uint32_t unwritten; self->Unwritten=unwritten; self->LastTick=tick; self->Interval=500;
    }
    for(std::uint32_t i=0;i<self->LineCount;++i) {
        const auto missing=self->LineCount-static_cast<std::uint32_t>(self->Lines.Last-self->Lines.First);
        if(i<missing) {
            game_stl::WString blank; blank.Size=0; blank.Capacity=7; blank.Buffer[0]=0;
            leaf::Assign_Wide_Text_TC(&blank,L" ",1);
            Replace_Draw_Text_UL(self,&blank,static_cast<std::int32_t>(i)); game_stl::Tidy(&blank);
        } else Replace_Draw_Text_UL(self,self->Lines.First+(i-missing),static_cast<std::int32_t>(i));
    }
    Replace_Draw_Text_UL(self,&self->Text,static_cast<std::int32_t>(self->LineCount));
}
REIMPL_REPLACE(0x14007d7b0,leaf::Update_Text_Draw_XP);
void* Collect_Weighted_Masks_XP(void* object,std::uintptr_t argument,std::uintptr_t extra) {
    auto* vector=reinterpret_cast<game_stl::Vector<Weighted_Mask_XP>*>(engine::ai::Weighted_Masks());
    if(vector->Last-vector->First!=0) vector->Last=vector->First;
    auto* self=static_cast<Mask_Owner_XP*>(object);
    for(auto** item=self->First;item!=self->Last;++item) {
        U64 mask=0; float weight=0.0f;
        // Signature from call site 0x1403740e3: rcx receiver, rdx/r8
        // preserved input parameters, r9 mask output, stack weight output.
        using Query=void(*)(void*,std::uintptr_t,std::uintptr_t,U64*,float*);
        (*reinterpret_cast<Query**>(*item))[7](*item,argument,extra,&mask,&weight);
        if(mask && weight!=0.0f) {
            auto bits=static_cast<std::uint32_t>(mask);
            while(bits) {
                unsigned long index; _BitScanForward(&index,bits);
                const auto bit=std::uint32_t{1}<<index;
                Weighted_Mask_XP record; record.Mask=static_cast<std::int32_t>(bit); record.Weight=weight;
                if(vector->Last==vector->End) Insert_Quad_Vector_TB(vector,vector->Last,&record);
                else { *vector->Last=record; ++vector->Last; }
                bits &= ~bit;
            }
        }
    }
    return vector;
}
REIMPL_REPLACE(0x140374010,leaf::Collect_Weighted_Masks_XP);
void Append_Spaced_Ribbon_Point_XP(void* object,const float* position) {engine::graphics::Emit_Dynamic_Terrain_Track_Point(*static_cast<engine::graphics::Terrain_Ribbon*>(object),position);}
REIMPL_REPLACE(0x140159970,leaf::Append_Spaced_Ribbon_Point_XP);

void* Construct_Player_Wrapper_XP(void* object) {
 return engine::lua::Construct_Player_Wrapper(object);
}
REIMPL_REPLACE(0x140600d00,leaf::Construct_Player_Wrapper_XP);

void Create_Connection_Line_XP(void*,void* source,void* destination) {
    auto* from=static_cast<Line_Endpoint_XP*>(source); auto* to=static_cast<Line_Endpoint_XP*>(destination);
    auto* manager=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 0x1403f4b88: rcx manager; rdx and r8
    // retain this function's two endpoint parameters.
    using GetScene=void*(*)(void*,void*,void*);
    void* scene=(*reinterpret_cast<GetScene**>(manager))[32](manager,source,destination);
    auto* owner=from->Owner;
    float color[16]; Copy_Float4(color,engine::config::Game_Constants_Field<float,0x11f5c>());
    const float width=*engine::config::Game_Constants_Field<float,0x11f6c>();
    const auto offset=*engine::config::Game_Constants_Field<Position_XP,0x11f70>();
    Position_XP start{from->Position.X+offset.X,from->Position.Y+offset.Y,from->Position.Z+offset.Z};
    Position_XP end{to->Position.X+offset.X,to->Position.Y+offset.Y,to->Position.Z+offset.Z};
    auto* memory=game_stl::Game_New(0x20);
    auto* holder=memory?static_cast<Line_Holder_XP*>(Construct_Line_Holder_OY(memory,0)):nullptr;
    Line_Record_XP record; record.Holder=holder; record.Id=to->Id;
    void* previous=holder->Scene;
    const char* texture=engine::config::Game_Constants_Field<game_stl::String,0x70>()->c_str();
    if(previous && previous!=scene && holder->Model) {
        // Signature from call site 0x1403f4c92: rcx old scene, rdx model.
        using Remove=void(*)(void*,void*); (*reinterpret_cast<Remove**>(previous))[6](previous,holder->Model);
    }
    holder->Scene=scene;
    const bool made=Create_Line_SI(holder->Line,&start.X,&end.X,texture,color,width,nullptr,1);
    if(made && (!holder->Attached || previous!=holder->Scene)) {
        holder->Attached=1;
        void* block=game_stl::Game_New(0x150);
        void* model=block?ModelClass_Construct_RO(block):nullptr;
        void* current=holder->Model;
        if(current!=model) {
            // Signatures from call sites 0x1403f4d0b/0x1403f4d1d: rcx only.
            using Ref=void(*)(void*);
            if(current) (*reinterpret_cast<Ref**>(current))[1](current);
            holder->Model=model; current=model;
            if(model) { (*reinterpret_cast<Ref**>(model))[0](model); current=holder->Model; }
        }
        engine::graphics::Set_Model_Renderable(current,nullptr);
        engine::graphics::Set_Model_Renderable(holder->Model,holder->Line);
        // Signature from call site 0x1403f4d41: rcx scene, rdx model.
        using Add=void(*)(void*,void*); (*reinterpret_cast<Add**>(holder->Scene))[5](holder->Scene,holder->Model);
    }
    if(owner->Lines.Last==owner->Lines.End) Insert_Record16_SX(&owner->Lines,owner->Lines.Last,&record);
    else { *owner->Lines.Last=record; ++owner->Lines.Last; }

}
REIMPL_REPLACE(0x1403f4b50,leaf::Create_Connection_Line_XP);
std::uint32_t Load_Personality_File_XP(void* owner,const void* filename,std::uint8_t replace) {
 if(!owner||!filename)return 0;auto* name=static_cast<const game_stl::String*>(filename);std::string path(name->c_str());
 engine_xml::Document doc;struct Clear{engine_xml::Document& D;~Clear(){engine_xml::Clear(D);}} clear{doc};
 if(static_cast<std::int32_t>(engine_xml::Load(doc,path,true))<0)return 0;
 auto* p=static_cast<engine::ai::Personality*>(Create_Personality_XN(&doc));if(!p)return 0;
 struct Guard{engine::ai::Personality* P;~Guard(){engine::ai::Destroy_Personality(P);}} guard{p};
 void* current=engine::ai::Find_Personality(owner,&p->Name);
 if(!current){if(!engine::ai::Insert_Personality(owner,p))return 0;guard.P=nullptr;return 1;}
 if(!replace)return 0;
 // Native replacement is incremental and ignores field-load status. A failed
 // second file acquisition is rejected explicitly instead of parsing stale state.
 if(static_cast<std::int32_t>(engine_xml::Load(doc,path,true))<0)return 0;
 Load_Personality_WN(current,&doc);return 1;
}

REIMPL_REPLACE(0x1404e9ad0,leaf::Load_Personality_File_XP);

void Open_Sample_Readme_XP(void* window,const char* sample) {
    char path[0x400],module[0x104],stem[0x104],sdk[0x104];
    auto copy=*reimpl::at<decltype(&lstrcpyA)>(reimpl::Import::KERNEL32_lstrcpyA);
    auto append=*reimpl::at<decltype(&lstrcatA)>(reimpl::Import::KERNEL32_lstrcatA);
    auto attributes=*reimpl::at<decltype(&GetFileAttributesA)>(reimpl::Import::KERNEL32_GetFileAttributesA);
    copy(path,reimpl::at<char>(0x1407ff8a8)); copy(module,reimpl::at<char>(0x1407ff8a8));
    copy(stem,reimpl::at<char>(0x1407ff8a8)); copy(sdk,reimpl::at<char>(0x1407ff8a8));
    bool found=false;
    if(sample) {
        HKEY key;
        const auto opened=(*reimpl::at<decltype(&RegOpenKeyExA)>(reimpl::Import::ADVAPI32_RegOpenKeyExA))(HKEY_LOCAL_MACHINE,reimpl::at<char>(0x14081bf60),0,0x20019,&key);
        if(!opened) {
            DWORD bytes=0x104,type;
            auto queried=(*reimpl::at<decltype(&RegQueryValueExA)>(reimpl::Import::ADVAPI32_RegQueryValueExA))(key,reimpl::at<char>(0x14081bf80),nullptr,&type,reinterpret_cast<BYTE*>(sdk),&bytes);
            sdk[0x103]=0;
            if(!queried) {
                // 0x1401a84b0 is variadic (homes r9 and builds a va_list).
                // The existing GUID-only entry has a different parameter type.
                reimpl::original<std::int32_t(*)(char*,std::size_t,const char*,...)>(0x1401a84b0)(path,0x3ff,reimpl::at<char>(0x14081bfa0),sdk,sample);
                path[0x3ff]=0; found=attributes(path)!=INVALID_FILE_ATTRIBUTES;
            }
        }
        // Preserve the failed-open path's unwritten HKEY argument.
        (*reimpl::at<decltype(&RegCloseKey)>(reimpl::Import::ADVAPI32_RegCloseKey))(key);
    }
    (*reimpl::at<decltype(&GetModuleFileNameA)>(reimpl::Import::KERNEL32_GetModuleFileNameA))(nullptr,module,0x104); module[0x103]=0;
    auto last=[](char* text,int ch){return reimpl::original<char*(*)(char*,int)>(0x140783b80)(text,ch);};
    if(auto* slash=last(module,0x5c)) {
        reimpl::original<char*(*)(char*,const char*,std::size_t)>(0x140783a84)(stem,slash+1,0x104); stem[0x103]=0; *slash=0;
        if(auto* dot=last(stem,0x2e)) *dot=0;
    }
    if(!found) {
        // The inline copy loops have the ordinary strcpy semantics.
        auto copy_module=[&] { std::size_t i=0; do { path[i]=module[i]; } while(module[i++]); };
        copy_module(); if(auto* slash=last(path,0x5c)) *slash=0;
        append(path,reimpl::at<char>(0x140802234)); append(path,stem); append(path,reimpl::at<char>(0x14081bfb8));
        found=attributes(path)!=INVALID_FILE_ATTRIBUTES;
        if(!found) { copy_module(); append(path,reimpl::at<char>(0x14081bfb8)); found=attributes(path)!=INVALID_FILE_ATTRIBUTES; }
        if(!found) { copy_module(); if(auto* slash=last(path,0x5c)) *slash=0; append(path,reimpl::at<char>(0x14081bfb8)); found=attributes(path)!=INVALID_FILE_ATTRIBUTES; }
        if(!found) { copy_module(); if(auto* slash=last(path,0x5c)) *slash=0; if(auto* slash=last(path,0x5c)) *slash=0; append(path,reimpl::at<char>(0x14081bfb8)); found=attributes(path)!=INVALID_FILE_ATTRIBUTES; }
    }
    if(found) {
        const auto library=(*reimpl::at<decltype(&LoadLibraryA)>(reimpl::Import::KERNEL32_LoadLibraryA))(reimpl::at<char>(0x1408029d0));
        if(library) {
            const auto address=(*reimpl::at<decltype(&GetProcAddress)>(reimpl::Import::KERNEL32_GetProcAddress))(library,reimpl::at<char>(0x14081bfc8));
            // Signature from call site 0x1401a7f79: HWND, verb, path,
            // null parameters, null directory, and 32-bit show command 5.
            using Execute=std::uintptr_t(*)(void*,const char*,const char*,std::uint32_t,void*,std::uint32_t);
            const bool success=address && reinterpret_cast<Execute>(address)(window,reimpl::at<char>(0x140802f50),path,0,nullptr,5)>0x20;
            (*reimpl::at<decltype(&FreeLibrary)>(reimpl::Import::KERNEL32_FreeLibrary))(library);
            if(success) return;
        }
    }
    (*reimpl::at<decltype(&MessageBoxA)>(reimpl::Import::USER32_MessageBoxA))(static_cast<HWND>(window),reimpl::at<char>(0x14081bff0),reimpl::at<char>(0x14081bfd8),0x30);
}
REIMPL_REPLACE(0x1401a7c20,leaf::Open_Sample_Readme_XP);

void* Load_Bitfield_Converter_XP(const void* prefix,const void* name){return foundation::Load_UInt64_Enum(static_cast<const game_stl::String*>(prefix),static_cast<const game_stl::String*>(name));}
REIMPL_REPLACE(0x14046b350,leaf::Load_Bitfield_Converter_XP);

std::uintptr_t Apply_Water_Effect_XP(void* object,void* context) {return engine::graphics::Begin_Terrain_Water_Effect(object,context);}

void Rebuild_Session_Entries_XP() {
    auto* entries=reimpl::at<Entry_Vector_XP>(0x140a116b8);
    if(entries->Data) {
        if(entries->Capacity&0x80000000u) {
            const auto heap=(*reimpl::at<decltype(&GetProcessHeap)>(reimpl::Import::KERNEL32_GetProcessHeap))();
            (*reimpl::at<decltype(&HeapFree)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,entries->Data);
        } else Destroy_GameEntry_Vector(entries->Data,3);
        entries->Capacity &= 0x80000000u; entries->Data=nullptr; entries->Count=0;
    }
    auto* sessions=engine::net::Broadcaster_Field<Sessions_XP>(0xd0);
    for(std::int32_t i=0;i<sessions->Count;++i) {
        auto* session=sessions->Data+i;
        if(session->Kind!=1) continue;
        Game_Entry_XP record;
        Empty_Wide_XP(record.Name); Empty_Wide_XP(record.Address); Empty_Wide_XP(record.EmptyA);
        Empty_Wide_XP(record.Description); Empty_Wide_XP(record.EmptyB); Empty_Wide_XP(record.EmptyC);
        Assign_Wide_XP(record.Name,session->Name); record.Identifier=session->Identifier;
        record.Disabled=session->Enabled==0?1u:0u; Assign_Wide_XP(record.Description,session->Description);
        record.Count=1; record.Index=session->Index==-1?0:session->Index;
        record.ValueC0=session->Value108; record.ValueC4=session->Value10C; record.ValueCC=session->Value110;
        if(!session->Address.Size) {
            record.HasAddress=0;
            leaf::Assign_Wide_Text_TC(&record.Address,reimpl::at<wchar_t>(0x1407ff7e8),0);
        } else { record.HasAddress=1; Assign_Wide_XP(record.Address,session->Address); }
        const auto capacity=static_cast<std::int32_t>(entries->Capacity<<1)>>1;
        if(capacity<=entries->Count) {
            auto growth=capacity/10; if(growth<10) growth=10;
            Resize_Game_Entries_NO(entries,static_cast<std::uint32_t>(capacity+growth),0,1);
        }
        auto* destination=entries->Data+entries->Count; ++entries->Count; Assign_Wide_Record_CB(destination,&record);
        game_stl::Tidy(&record.EmptyC); game_stl::Tidy(&record.EmptyB); game_stl::Tidy(&record.Description);
        game_stl::Tidy(&record.EmptyA); game_stl::Tidy(&record.Address); game_stl::Tidy(&record.Name);
    }
    for(std::int32_t i=0;i<sessions->Count;++i) {
        auto* session=sessions->Data+i;
        if(session->Kind!=2) continue;
        for(std::int32_t j=0;j<entries->Count;++j) {
            const auto& name=entries->Data[j].Name;
            if(name.Size!=session->Name.Size) continue;
            const auto* a=name.c_str(); const auto* b=session->Name.c_str(); U64 n=0;
            while(n<name.Size && a[n]==b[n]) ++n;
            if(n==name.Size) { ++entries->Data[j].Count; break; }
        }
    }
}
REIMPL_REPLACE(0x1400b45b0,leaf::Rebuild_Session_Entries_XP);

namespace {
// Fleet UI owner: scene fields are RtsSceneClass (14030ae50/140272100).
struct Pick_Node_XP { Pick_Node_XP *Left,*Parent,*Right; unsigned char Color,Nil,Pad[14]; void** Value; };
static_assert(offsetof(Pick_Node_XP,Left)==0); static_assert(offsetof(Pick_Node_XP,Parent)==8);
static_assert(offsetof(Pick_Node_XP,Right)==16); static_assert(offsetof(Pick_Node_XP,Nil)==25); static_assert(offsetof(Pick_Node_XP,Value)==40);
struct Pick_UI_XP {
 unsigned char A[0xfb8]; void *Scene,*Camera,*Alternate,*AlternateCamera,*Overlay;
 unsigned char B[0x1138-0xfe0]; void** First; int FirstCount;
 unsigned char C[0x1150-0x1144]; void** Second; int SecondCount;
 unsigned char D[0x1ff8-0x115c]; Pick_Node_XP* Head;
 unsigned char E[0x2070-0x2000]; void* Optional[4];
 unsigned char F[0x20ac-0x2090]; unsigned char OptionalEnabled;
 unsigned char G[0x20d0-0x20ad]; void *Special,*ModeThree;
 unsigned char H[0x211c-0x20e0]; int Mode;
 unsigned char I[0x212c-0x2120]; float Mouse[2];
 unsigned char J[0x2189-0x2134]; unsigned char Inhibit;
 unsigned char K[0x21a0-0x218a]; void* Selected;
 unsigned char L[0x2699-0x21a8]; unsigned char Disabled,Unused,SelectionMode;
};
static_assert(offsetof(Pick_UI_XP,Scene)==0xfb8);
static_assert(offsetof(Pick_UI_XP,Camera)==0xfc0);
static_assert(offsetof(Pick_UI_XP,Alternate)==0xfc8);
static_assert(offsetof(Pick_UI_XP,AlternateCamera)==0xfd0);
static_assert(offsetof(Pick_UI_XP,Overlay)==0xfd8);
static_assert(offsetof(Pick_UI_XP,First)==0x1138);
static_assert(offsetof(Pick_UI_XP,FirstCount)==0x1140);
static_assert(offsetof(Pick_UI_XP,Second)==0x1150);
static_assert(offsetof(Pick_UI_XP,SecondCount)==0x1158);
static_assert(offsetof(Pick_UI_XP,Head)==0x1ff8);
static_assert(offsetof(Pick_UI_XP,Optional)==0x2070);
static_assert(offsetof(Pick_UI_XP,OptionalEnabled)==0x20ac);
static_assert(offsetof(Pick_UI_XP,Special)==0x20d0);
static_assert(offsetof(Pick_UI_XP,ModeThree)==0x20d8);
static_assert(offsetof(Pick_UI_XP,Mode)==0x211c);
static_assert(offsetof(Pick_UI_XP,Mouse)==0x212c);
static_assert(offsetof(Pick_UI_XP,Inhibit)==0x2189);
static_assert(offsetof(Pick_UI_XP,Selected)==0x21a0);
static_assert(offsetof(Pick_UI_XP,Disabled)==0x2699);
static_assert(offsetof(Pick_UI_XP,SelectionMode)==0x269b);

struct Pick_State_XP { unsigned char Pad[0x44]; int Mode; };
static_assert(offsetof(Pick_State_XP,Mode)==0x44);
struct Pick_Widget_XP { unsigned char Pad[0x28]; void* Parent; };
static_assert(offsetof(Pick_Widget_XP,Parent)==0x28);
struct Pick_Box_XP { unsigned char Pad[8]; float Center[3],Size[3]; unsigned char Tail[0x30-0x20]; float Scale; };
static_assert(offsetof(Pick_Box_XP,Center)==8); static_assert(offsetof(Pick_Box_XP,Size)==0x14); static_assert(offsetof(Pick_Box_XP,Scale)==0x30);
}
bool Select_Mouse_Widget_XP(void* object,const float* input,void** output) {
 auto* self=static_cast<Pick_UI_XP*>(object);
 if(!self->Mode || self->Disabled) return false;
 void* scene=self->Scene; self->Mouse[0]=input[0]; self->Mouse[1]=input[1]; self->Selected=nullptr;
 auto state=[](){return engine::graphics::Galactic_Camera<Pick_State_XP>();};
 auto ray=[&](float* origin,float* direction,const float* mouse){Camera_Pixel_Ray_RY(self->Camera,_mm_cvttss_si32(_mm_set_ss(mouse[0])),_mm_cvttss_si32(_mm_set_ss(mouse[1])),origin,direction);};
 // Signature from call sites 1402fbfb1,1402fc011,1402fc0a8/0ed/132/174,
 // 1402fc232/23a and 1402fc31d: RCX widget, RAX box; other args volatile.
 auto box=[](void* widget,int slot=76){return (*reinterpret_cast<Pick_Box_XP*(***)(void*)>(widget))[slot](widget);};
 auto hit=[&](const float* origin,Pick_Box_XP* bounds){return reimpl::original<bool(*)(void*,const float*,const float*,const float*,float)>(0x1403ce7c0)(self,origin,bounds->Center,bounds->Size,bounds->Scale);};
 // Signature from call sites 1402fbd76,1402fbf2b,1402fc364:
 // RCX widget,RDX mouse; R8 at 1402fbf2b is vtable addressing scratch.
 auto click=[](void* widget,const float* mouse){(*reinterpret_cast<void(***)(void*,const float*)>(widget))[62](widget,mouse);};
 auto select=[&](void* widget){if(!widget)return false; click(widget,input);self->Selected=widget;if(output)*output=widget;return true;};
 auto flagged=[](void* widget){return leaf_c::Has_Flag2_In_Chain(reinterpret_cast<leaf_c::FlagNode*>(widget));};
 if(self->Mode==1 && state() && state()->Mode==3 && self->Special) {
  // Signature from call site 1402fbd10: RCX widget; untouched input RDX/R8.
  auto* bounds=(*reinterpret_cast<Pick_Box_XP*(***)(void*,const float*,void**)>(self->Special))[76](self->Special,input,output);
  float origin[4],direction[4]; ray(origin,direction,self->Mouse);
  if(hit(origin,bounds)){click(self->Special,input);self->Selected=self->Special;if(output)*output=self->Special;return true;}
 }
 if(!scene)return false;
 const float x=input[0]/static_cast<float>(Read_First_Of_Zeroed_Pair());
 const float y=input[1]/static_cast<float>(Read_Second_Of_Zeroed_Pair());
 void* detail;
 // RtsSceneClass slot11, implementation 140267070 (SceneClass and
 // SimpleSceneClass share it); exact float positions from implementation.
 using Pick=void*(*)(void*,float,float,void*,bool(*)(void*),void**);
 auto pick=[&](void* receiver,void* camera){return (*reinterpret_cast<Pick**>(receiver))[11](receiver,x,y,camera,nullptr,&detail);};
 if(pick(self->Alternate,self->AlternateCamera)||pick(self->Overlay,self->Camera)||pick(scene,self->Camera)) {
  if(!detail)return true;
  void* widget=Select_Named_Fleet_Widget_XM(self,static_cast<const char*>(detail));
  if(!widget)return true;
  if(auto* parent=static_cast<Pick_Widget_XP*>(widget)->Parent)widget=parent;
  if(!flagged(widget)||!reimpl::original<std::uint8_t(*)(void*)>(0x14034ce90)(widget)){if(output)*output=widget;return true;}
  if(output)*output=nullptr;
 }
 if(self->Mode==1){
  void* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x242));
  if(widget&&!flagged(widget))return false;
  if(!state()||state()->Mode)return false;
  widget=Hit_Campaign_Panels_TH(self,input);if(!widget)return false;
  if(!self->Inhibit&&Can_Combine_Fleet_Components_XK(self,widget)){click(widget,self->Mouse);self->Selected=widget;}
  if(output)*output=widget;return false;
 }
 float origin[4],direction[4];ray(origin,direction,input);
 bool found=false;void* widget=nullptr;
 for(int i=0;i<self->FirstCount;++i){widget=self->First[i];if(hit(origin,box(widget))){found=true;break;}}
 if(!found)for(int i=0;i<self->SecondCount;++i){widget=self->Second[i];if(hit(origin,box(widget))){found=true;break;}}
 if(found&&widget)return select(widget);
 if(self->Mode!=1&&self->OptionalEnabled){
  float optionalOrigin[4],optionalDirection[4];ray(optionalOrigin,optionalDirection,input);
  for(int i=0;i<4;++i)if(self->Optional[i]&&hit(optionalOrigin,box(self->Optional[i]))){widget=self->Optional[i];if(widget)return select(widget);break;}
 }
 if(self->Mode==2){
  if(self->SelectionMode==2)return false;
  float treeOrigin[4],treeDirection[4];ray(treeOrigin,treeDirection,input);
  auto* node=self->Head->Left;
  while(node!=self->Head){
   widget=*node->Value;
   if(!flagged(widget)&&hit(treeOrigin,box(widget,self->SelectionMode==0?77:76)))return select(widget);
   if(node->Right->Nil){auto* parent=node->Parent;while(!parent->Nil&&node==parent->Right){node=parent;parent=parent->Parent;}node=parent;}
   else {node=node->Right;while(!node->Left->Nil)node=node->Left;}
  }
  return false;
 }
 if(self->Mode!=3||!self->ModeThree)return false;
 float finalOrigin[4],finalDirection[4];ray(finalOrigin,finalDirection,input);
 if(!hit(finalOrigin,box(self->ModeThree)))return false;
 return select(self->ModeThree);
}
REIMPL_REPLACE(0x1402fbc70,leaf::Select_Mouse_Widget_XP);

} // namespace leaf
