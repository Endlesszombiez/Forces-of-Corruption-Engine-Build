#include "game/modes/land_search.hpp"
#include "game/modes/terrain_grid.hpp"
#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "game/leaf/leaf_dh/attachment_preference_score.hpp"
#include "game/leaf/leaf_dh/attachment_preference.hpp"
#include "game/collision/object_extents.hpp"
#include "game/leaf/leaf_l/keyed_lookup.hpp"
#include "game/leaf/leaf_k/scaled_field_3a0.hpp"
#include "game/leaf/leaf_o/model_index_flag.hpp"
#include "game/foundation/uint32_pointer_map.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/render/draw_text.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
// Recovery group leaf_ne. Original names are unknown except RTTI class names.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ne/leaf_api_ne.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include <cstddef>
#include <cstdint>
#include <cmath>
#include <cstring>
#include <intrin.h>

namespace {
template<class F> F Slot(void* object, std::size_t slot) { return (*static_cast<F**>(object))[slot]; }
struct Vec3 { float X, Y, Z; };
static_assert(sizeof(Vec3)==12);
// Partial layouts below are read directly by the assigned disassembly.
// DrawTextClass; constructors 14025b070/14025b580 install TextureRectClass at +c0.
struct Text {
    std::uint8_t Pad_0[0x1c];
    float X;
    float Y;
    std::uint8_t Pad_24[0x3c];
    std::int32_t Width;
    std::int32_t Height;
    std::uint8_t Pad_68[0x58];
    void* Texture;
};
static_assert(offsetof(Text, X)==0x1c);
static_assert(offsetof(Text, Y)==0x20);
static_assert(offsetof(Text, Width)==0x60);
static_assert(offsetof(Text, Height)==0x64);
static_assert(offsetof(Text, Texture)==0xc0);
// Player record deserializer: each Chunk_N is the payload of micro chunk N.
struct PlayerRecord {
    std::uint8_t Pad_0[0x28];
    game_stl::WString Label;
    std::uint8_t Chunk_1[4];
    std::uint8_t Chunk_2[4];
    std::uint8_t Chunk_3[4];
    std::uint8_t Chunk_66[4];
    std::uint8_t Pad_58[0x8];
    std::uint8_t Chunk_4[1];
    std::uint8_t Chunk_5[1];
    std::uint8_t Chunk_22[1];
    std::uint8_t Pad_63[0x5];
    void* Faction;
    std::uint8_t Chunk_7[4];
    std::uint8_t Chunk_44[4];
    std::uint8_t Chunk_31[4];
    std::uint8_t Chunk_32[4];
    std::uint8_t Chunk_33[4];
    std::uint8_t Chunk_9[4];
    std::uint8_t Chunk_11[4];
    std::uint8_t Pad_8c[0xf4];
    std::uint8_t Chunk_21[1];
    std::uint8_t Chunk_19[1];
    std::uint8_t Pad_182[0x2];
    std::uint8_t Chunk_27[1];
    std::uint8_t Pad_185[0x3];
    void* Type;
    std::uint8_t Pad_190[0x1d8];
    std::uint8_t Chunk_8[4];
    std::uint8_t Pad_36c[0x30];
    std::uint8_t Chunk_28[1];
    std::uint8_t Pad_39d[0x23];
    std::uint8_t Chunk_58[1];
    std::uint8_t Pad_3c1[0x1f];
    std::uint8_t Chunk_51[12];
    std::uint8_t Chunk_52[12];
    std::uint8_t Chunk_53[3];
    std::uint8_t Pad_3fb[0x1];
    std::uint8_t Chunk_54[4];
    std::uint8_t Chunk_57[1];
    std::uint8_t Pad_401[0x3];
    std::uint8_t Chunk_59[4];
    std::uint8_t Pad_408[0x40];
    std::uint8_t Chunk_67[1];
    std::uint8_t Chunk_68[1];
    std::uint8_t Pad_44a[0x2];
    std::uint8_t Chunk_64[4];
    std::uint8_t Chunk_65[4];
    std::uint8_t Chunk_69[4];
    std::uint8_t Chunk_71[32];
    std::uint8_t Pad_478[0x4];
    std::uint8_t Chunk_72[4];
    std::uint8_t Chunk_73[4];
};
static_assert(offsetof(PlayerRecord, Label)==0x28);
static_assert(offsetof(PlayerRecord, Chunk_1)==0x48);
static_assert(offsetof(PlayerRecord, Chunk_2)==0x4c);
static_assert(offsetof(PlayerRecord, Chunk_3)==0x50);
static_assert(offsetof(PlayerRecord, Chunk_66)==0x54);
static_assert(offsetof(PlayerRecord, Chunk_4)==0x60);
static_assert(offsetof(PlayerRecord, Chunk_5)==0x61);
static_assert(offsetof(PlayerRecord, Chunk_22)==0x62);
static_assert(offsetof(PlayerRecord, Faction)==0x68);
static_assert(offsetof(PlayerRecord, Chunk_7)==0x70);
static_assert(offsetof(PlayerRecord, Chunk_44)==0x74);
static_assert(offsetof(PlayerRecord, Chunk_31)==0x78);
static_assert(offsetof(PlayerRecord, Chunk_32)==0x7c);
static_assert(offsetof(PlayerRecord, Chunk_33)==0x80);
static_assert(offsetof(PlayerRecord, Chunk_9)==0x84);
static_assert(offsetof(PlayerRecord, Chunk_11)==0x88);
static_assert(offsetof(PlayerRecord, Chunk_21)==0x180);
static_assert(offsetof(PlayerRecord, Chunk_19)==0x181);
static_assert(offsetof(PlayerRecord, Chunk_27)==0x184);
static_assert(offsetof(PlayerRecord, Type)==0x188);
static_assert(offsetof(PlayerRecord, Chunk_8)==0x368);
static_assert(offsetof(PlayerRecord, Chunk_28)==0x39c);
static_assert(offsetof(PlayerRecord, Chunk_58)==0x3c0);
static_assert(offsetof(PlayerRecord, Chunk_51)==0x3e0);
static_assert(offsetof(PlayerRecord, Chunk_52)==0x3ec);
static_assert(offsetof(PlayerRecord, Chunk_53)==0x3f8);
static_assert(offsetof(PlayerRecord, Chunk_54)==0x3fc);
static_assert(offsetof(PlayerRecord, Chunk_57)==0x400);
static_assert(offsetof(PlayerRecord, Chunk_59)==0x404);
static_assert(offsetof(PlayerRecord, Chunk_67)==0x448);
static_assert(offsetof(PlayerRecord, Chunk_68)==0x449);
static_assert(offsetof(PlayerRecord, Chunk_64)==0x44c);
static_assert(offsetof(PlayerRecord, Chunk_65)==0x450);
static_assert(offsetof(PlayerRecord, Chunk_69)==0x454);
static_assert(offsetof(PlayerRecord, Chunk_71)==0x458);
static_assert(offsetof(PlayerRecord, Chunk_72)==0x47c);
static_assert(offsetof(PlayerRecord, Chunk_73)==0x480);
// Optional settings record; micro chunk ids name the serialized fields.
struct Settings {
    std::uint8_t Enabled;
    std::uint8_t Pad_1[0x1];
    std::uint8_t Chunk_6[1];
    std::uint8_t Pad_3[0x1];
    std::uint8_t Chunk_4[4];
    std::uint8_t Chunk_5[4];
    std::uint8_t Chunk_3[1];
    std::uint8_t Chunk_2[1];
    std::uint8_t Chunk_7[1];
    std::uint8_t Chunk_1[1];
    std::uint8_t Chunk_31[1];
    std::uint8_t Pad_11[0x3];
    std::uint8_t Chunk_10[4];
    std::uint8_t Chunk_11[4];
    std::uint8_t Chunk_12[4];
    std::uint8_t Chunk_9[1];
    std::uint8_t Chunk_8[1];
    std::uint8_t Chunk_13[1];
    std::uint8_t Pad_23[0x2d];
    std::uint8_t Chunk_29[4];
    std::uint8_t Chunk_30[4];
    std::uint8_t Chunk_23[1];
    std::uint8_t Chunk_24[1];
    std::uint8_t Chunk_25[1];
    std::uint8_t Chunk_26[1];
    std::uint32_t Triple[3];
    std::uint8_t Chunk_14[1];
    std::uint8_t Chunk_15[1];
    std::uint8_t Pad_6a[0x2];
    std::uint8_t Chunk_16[4];
    std::uint8_t Chunk_19[4];
    std::uint8_t Chunk_20[4];
    std::uint8_t Chunk_21[4];
    std::uint8_t Chunk_22[4];
    std::uint8_t Chunk_18[1];
    std::uint8_t Chunk_27[1];
    std::uint8_t Chunk_28[1];
    std::uint8_t Chunk_32[1];
};
static_assert(offsetof(Settings, Enabled)==0x0);
static_assert(offsetof(Settings, Chunk_6)==0x2);
static_assert(offsetof(Settings, Chunk_4)==0x4);
static_assert(offsetof(Settings, Chunk_5)==0x8);
static_assert(offsetof(Settings, Chunk_3)==0xc);
static_assert(offsetof(Settings, Chunk_2)==0xd);
static_assert(offsetof(Settings, Chunk_7)==0xe);
static_assert(offsetof(Settings, Chunk_1)==0xf);
static_assert(offsetof(Settings, Chunk_31)==0x10);
static_assert(offsetof(Settings, Chunk_10)==0x14);
static_assert(offsetof(Settings, Chunk_11)==0x18);
static_assert(offsetof(Settings, Chunk_12)==0x1c);
static_assert(offsetof(Settings, Chunk_9)==0x20);
static_assert(offsetof(Settings, Chunk_8)==0x21);
static_assert(offsetof(Settings, Chunk_13)==0x22);
static_assert(offsetof(Settings, Chunk_29)==0x50);
static_assert(offsetof(Settings, Chunk_30)==0x54);
static_assert(offsetof(Settings, Chunk_23)==0x58);
static_assert(offsetof(Settings, Chunk_24)==0x59);
static_assert(offsetof(Settings, Chunk_25)==0x5a);
static_assert(offsetof(Settings, Chunk_26)==0x5b);
static_assert(offsetof(Settings, Triple)==0x5c);
static_assert(offsetof(Settings, Chunk_14)==0x68);
static_assert(offsetof(Settings, Chunk_15)==0x69);
static_assert(offsetof(Settings, Chunk_16)==0x6c);
static_assert(offsetof(Settings, Chunk_19)==0x70);
static_assert(offsetof(Settings, Chunk_20)==0x74);
static_assert(offsetof(Settings, Chunk_21)==0x78);
static_assert(offsetof(Settings, Chunk_22)==0x7c);
static_assert(offsetof(Settings, Chunk_18)==0x80);
static_assert(offsetof(Settings, Chunk_27)==0x81);
static_assert(offsetof(Settings, Chunk_28)==0x82);
static_assert(offsetof(Settings, Chunk_32)==0x83);
struct ObjectType {
    std::uint8_t Pad_0[0x4dc];
    float Height;
    std::uint8_t Pad_4e0[0x11bc];
    std::int32_t Category;
    std::uint8_t Pad_16a0[0x4c8];
    float Altitude;
    std::uint8_t Pad_1b6c[0x2b8];
    float LoweringScale;
};
static_assert(offsetof(ObjectType, Height)==0x4dc);
static_assert(offsetof(ObjectType, Category)==0x169c);
static_assert(offsetof(ObjectType, Altitude)==0x1b68);
static_assert(offsetof(ObjectType, LoweringScale)==0x1e24);
struct PairLink {
    std::uint8_t Pad_0[0x8];
    void* First;
    void* Second;
};
static_assert(offsetof(PairLink, First)==0x8);
static_assert(offsetof(PairLink, Second)==0x10);
struct PlanetData {
    std::uint8_t Pad_0[0x13c];
    std::int32_t BuiltId;
    void* BuiltType;
    std::int32_t Level;
};
static_assert(offsetof(PlanetData, BuiltId)==0x13c);
static_assert(offsetof(PlanetData, BuiltType)==0x140);
static_assert(offsetof(PlanetData, Level)==0x148);
// GameObjectClass: shared game_object.hpp and 140388720 establish receiver type.
struct Object {
    void* Vtable;
    std::uint8_t Pad_8[0x50];
    std::int32_t OwnerId;
    std::uint8_t Pad_5c[0x1c];
    Vec3 Position;
    Vec3 Angles;
    std::uint8_t Pad_90[0x18];
    void* Movement;
    std::uint8_t Pad_b0[0x8];
    PlanetData* Planet;
    std::uint8_t Pad_c0[0x90];
    PairLink* Pair;
    std::uint8_t Pad_158[0x140];
    ObjectType* Type;
    std::uint8_t Pad_2a0[0x30];
    void* Attachments;
    std::uint8_t Pad_2d8[0xcf];
    std::uint8_t Disabled;
};
static_assert(offsetof(Object, Vtable)==0x0);
static_assert(offsetof(Object, OwnerId)==0x58);
static_assert(offsetof(Object, Position)==0x78);
static_assert(offsetof(Object, Angles)==0x84);
static_assert(offsetof(Object, Movement)==0xa8);
static_assert(offsetof(Object, Planet)==0xb8);
static_assert(offsetof(Object, Pair)==0x150);
static_assert(offsetof(Object, Type)==0x298);
static_assert(offsetof(Object, Attachments)==0x2d0);
static_assert(offsetof(Object, Disabled)==0x3a7);
struct AttachmentType {
    std::uint8_t Pad_0[0x48];
    std::int32_t Id;
    std::uint8_t Enabled;
    std::uint8_t Kind;
};
static_assert(offsetof(AttachmentType, Id)==0x48);
static_assert(offsetof(AttachmentType, Enabled)==0x4c);
static_assert(offsetof(AttachmentType, Kind)==0x4d);
struct Attachment {
    std::uint8_t Pad_0[0x20];
    AttachmentType* Type;
    float Health;
};
static_assert(offsetof(Attachment, Type)==0x20);
static_assert(offsetof(Attachment, Health)==0x28);
struct AttachmentList {
    std::uint8_t Pad_0[0x8];
    Attachment** Data;
    std::int32_t Count;
};
static_assert(offsetof(AttachmentList, Data)==0x8);
static_assert(offsetof(AttachmentList, Count)==0x10);
struct StarbaseType {
    std::uint8_t Pad_0[0x8a0];
    std::int32_t MinimumLevel;
    std::uint8_t Pad_8a4[0x1c];
    StarbaseType* Next;
};
static_assert(offsetof(StarbaseType, MinimumLevel)==0x8a0);
static_assert(offsetof(StarbaseType, Next)==0x8c0);
struct PlayerFaction {
    std::uint8_t Pad_0[0x68];
    void* Faction;
};
static_assert(offsetof(PlayerFaction, Faction)==0x68);
struct OwnerId {
    std::uint8_t Pad_0[0xc];
    std::int32_t Id;
};
static_assert(offsetof(OwnerId, Id)==0xc);
// BaseComponentClass: global component table 140347b50 and the 14034cxxx methods.
struct Component {
    void* Vtable;
    std::uint8_t Pad_8[0x80];
    void* Model;
    std::uint8_t Pad_90[0x10];
    std::int32_t Index;
};
static_assert(offsetof(Component, Vtable)==0x0);
static_assert(offsetof(Component, Model)==0x88);
static_assert(offsetof(Component, Index)==0xa0);
struct UIOwner {
    std::uint8_t Pad_0[0x2a38];
    void* Dimensions;
};
static_assert(offsetof(UIOwner, Dimensions)==0x2a38);
struct Node32 {
    Node32* Next;
    Node32* Previous;
    std::uint32_t Key;
    std::uint8_t Pad_14[0x4];
    void* Light;
};
static_assert(offsetof(Node32, Next)==0x0);
static_assert(offsetof(Node32, Previous)==0x8);
static_assert(offsetof(Node32, Key)==0x10);
static_assert(offsetof(Node32, Light)==0x18);
struct Buckets32 {
    Node32* First;
    Node32* Last;
};
static_assert(offsetof(Buckets32, First)==0x0);
static_assert(offsetof(Buckets32, Last)==0x8);
struct Map32 {
    std::uint8_t Pad_0[0x4];
    float MaxLoad;
    Node32* Head;
    std::uint64_t Size;
    Buckets32* Buckets;
    std::uint8_t Pad_20[0x10];
    std::uint64_t Mask;
    std::uint64_t BucketCount;
};
static_assert(offsetof(Map32, MaxLoad)==0x4);
static_assert(offsetof(Map32, Head)==0x8);
static_assert(offsetof(Map32, Size)==0x10);
static_assert(offsetof(Map32, Buckets)==0x18);
static_assert(offsetof(Map32, Mask)==0x30);
static_assert(offsetof(Map32, BucketCount)==0x38);
struct LightEntry {
    std::uint32_t Key;
    std::uint8_t Pad_4[0x4];
    void* Light;
};
static_assert(offsetof(LightEntry, Key)==0x0);
static_assert(offsetof(LightEntry, Light)==0x8);
struct InsertResult {
    void* Node;
    std::uint8_t Inserted;
};
static_assert(offsetof(InsertResult, Node)==0x0);
static_assert(offsetof(InsertResult, Inserted)==0x8);
float Unsigned_Float(std::uint64_t value) {
    if (value < 0x8000000000000000ull) return static_cast<float>(static_cast<std::int64_t>(value));
    const float half=static_cast<float>(static_cast<std::int64_t>((value>>1)|(value&1)));
    return half+half;
}
// Original floor sequence retains the input when cvttss2si returns INT_MIN.
float Pixel_Floor(float value) {
    const std::int32_t integer=_mm_cvttss_si32(_mm_set_ss(value));
    if(integer==(-2147483647-1) || static_cast<float>(integer)==value) return value;
    std::uint32_t bits; std::memcpy(&bits,&value,4);
    return static_cast<float>(integer-static_cast<std::int32_t>(bits>>31));
}
Node32* Locate(Map32* map, std::uint64_t hash, std::uint32_t key, Node32** found) {
    const auto bucket=map->Buckets[hash&map->Mask];
    Node32* position=map->Head; *found=nullptr;
    if(bucket.Last!=map->Head) {
        Node32* node=bucket.Last;
        while(key<node->Key) {
            if(node==bucket.First) return node;
            node=node->Previous;
        }
        position=node->Next;
        if(key<=node->Key) *found=node;
    }
    return position;
}
} // namespace

namespace leaf {
std::uintptr_t DrawTextClass_Compute_Texture_Rect_NE(void* object, float* left, float* right, float* top, float* bottom) {
    return engine::graphics::Draw_Text_Edges(object,left,right,top,bottom);
}
REIMPL_REPLACE(0x14025b6c0, leaf::DrawTextClass_Compute_Texture_Rect_NE);

std::uint32_t Load_Player_Record_NE(void* object, void* input) {
    auto* self=static_cast<PlayerRecord*>(object); auto* reader=static_cast<ChunkReaderClass*>(input);
    game_stl::String faction{}; game_stl::Construct_Empty(&faction);
    std::int32_t format=0; std::uint8_t success=1;
    // The two-level jump table at 140285474/1402853d4 is decoded as these cases.
    while(reader->Open_Micro_Chunk()) {
        switch(reader->Cur_Micro_Chunk_Id()) {
        case 0: reader->Read_WString(reinterpret_cast<std::wstring*>(&self->Label),nullptr); break;
        case 6: reader->Read_String(reinterpret_cast<std::string*>(&faction),nullptr); break;
        case 10: {
            std::uint64_t saved=0;
            success &= static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));
            foundation::register_saved_identity(saved,reinterpret_cast<std::uint64_t>(object));
            break;
        }
        case 20: {
            std::int32_t id=-1; success &= static_cast<std::uint8_t>(reader->Read(&id,4,nullptr));
            self->Type=id==0?nullptr:Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),static_cast<std::uint32_t>(id));
            break;
        }
        case 70: reader->Read(&format,4,nullptr); break;
        case 1: reader->Read(self->Chunk_1,4,nullptr); break;
        case 2: reader->Read(self->Chunk_2,4,nullptr); break;
        case 3: reader->Read(self->Chunk_3,4,nullptr); break;
        case 4: reader->Read(self->Chunk_4,1,nullptr); break;
        case 5: reader->Read(self->Chunk_5,1,nullptr); break;
        case 7: reader->Read(self->Chunk_7,4,nullptr); break;
        case 8: reader->Read(self->Chunk_8,4,nullptr); break;
        case 9: reader->Read(self->Chunk_9,4,nullptr); break;
        case 11: reader->Read(self->Chunk_11,4,nullptr); break;
        case 19: reader->Read(self->Chunk_19,1,nullptr); break;
        case 21: reader->Read(self->Chunk_21,1,nullptr); break;
        case 22: reader->Read(self->Chunk_22,1,nullptr); break;
        case 27: reader->Read(self->Chunk_27,1,nullptr); break;
        case 28: reader->Read(self->Chunk_28,1,nullptr); break;
        case 31: reader->Read(self->Chunk_31,4,nullptr); break;
        case 32: reader->Read(self->Chunk_32,4,nullptr); break;
        case 33: reader->Read(self->Chunk_33,4,nullptr); break;
        case 44: reader->Read(self->Chunk_44,4,nullptr); break;
        case 51: reader->Read(self->Chunk_51,12,nullptr); break;
        case 52: reader->Read(self->Chunk_52,12,nullptr); break;
        case 53: reader->Read(self->Chunk_53,3,nullptr); break;
        case 54: reader->Read(self->Chunk_54,4,nullptr); break;
        case 57: reader->Read(self->Chunk_57,1,nullptr); break;
        case 58: reader->Read(self->Chunk_58,1,nullptr); break;
        case 59: reader->Read(self->Chunk_59,4,nullptr); break;
        case 64: reader->Read(self->Chunk_64,4,nullptr); break;
        case 65: reader->Read(self->Chunk_65,4,nullptr); break;
        case 66: reader->Read(self->Chunk_66,4,nullptr); break;
        case 67: reader->Read(self->Chunk_67,1,nullptr); break;
        case 68: reader->Read(self->Chunk_68,1,nullptr); break;
        case 69: reader->Read(self->Chunk_69,4,nullptr); break;
        case 71: if(format==8) reader->Read(self->Chunk_71,32,nullptr); break;
        case 72: reader->Read(self->Chunk_72,4,nullptr); break;
        case 73: reader->Read(self->Chunk_73,4,nullptr); break;
        default: break;
        }
        reader->Close_Micro_Chunk();
    }
    self->Faction=Find_Named_Element_Entry((&engine::factions::Primary()),&faction);
    game_stl::Tidy(&faction);
    return success;
}
REIMPL_REPLACE(0x140284fe0, leaf::Load_Player_Record_NE);

std::uint32_t Load_Optional_Settings_NE(void* object, void* input) {
    auto* self=static_cast<Settings*>(object); auto* reader=static_cast<ChunkReaderClass*>(input);
    std::uint8_t success=1;
    if(self->Enabled) while(reader->Open_Micro_Chunk()) {
        // Jump table 14044ba34: ids 1 through 32, default clears success.
        switch(reader->Cur_Micro_Chunk_Id()) {
        case 1: reader->Read(self->Chunk_1,1,nullptr); break;
        case 2: reader->Read(self->Chunk_2,1,nullptr); break;
        case 3: reader->Read(self->Chunk_3,1,nullptr); break;
        case 4: reader->Read(self->Chunk_4,4,nullptr); break;
        case 5: reader->Read(self->Chunk_5,4,nullptr); break;
        case 6: reader->Read(self->Chunk_6,1,nullptr); break;
        case 7: reader->Read(self->Chunk_7,1,nullptr); break;
        case 8: reader->Read(self->Chunk_8,1,nullptr); break;
        case 9: reader->Read(self->Chunk_9,1,nullptr); break;
        case 10: reader->Read(self->Chunk_10,4,nullptr); break;
        case 11: reader->Read(self->Chunk_11,4,nullptr); break;
        case 12: reader->Read(self->Chunk_12,4,nullptr); break;
        case 13: reader->Read(self->Chunk_13,1,nullptr); break;
        case 14: reader->Read(self->Chunk_14,1,nullptr); break;
        case 15: reader->Read(self->Chunk_15,1,nullptr); break;
        case 16: reader->Read(self->Chunk_16,4,nullptr); break;
        case 18: reader->Read(self->Chunk_18,1,nullptr); break;
        case 19: reader->Read(self->Chunk_19,4,nullptr); break;
        case 20: reader->Read(self->Chunk_20,4,nullptr); break;
        case 21: reader->Read(self->Chunk_21,4,nullptr); break;
        case 22: reader->Read(self->Chunk_22,4,nullptr); break;
        case 23: reader->Read(self->Chunk_23,1,nullptr); break;
        case 24: reader->Read(self->Chunk_24,1,nullptr); break;
        case 25: reader->Read(self->Chunk_25,1,nullptr); break;
        case 26: reader->Read(self->Chunk_26,1,nullptr); break;
        case 27: reader->Read(self->Chunk_27,1,nullptr); break;
        case 28: reader->Read(self->Chunk_28,1,nullptr); break;
        case 29: reader->Read(self->Chunk_29,4,nullptr); break;
        case 30: reader->Read(self->Chunk_30,4,nullptr); break;
        case 31: reader->Read(self->Chunk_31,1,nullptr); break;
        case 32: reader->Read(self->Chunk_32,1,nullptr); break;
        case 17:
            success &= static_cast<std::uint8_t>(reader->Read(&self->Triple[0],4,nullptr));
            success &= static_cast<std::uint8_t>(reader->Read(&self->Triple[1],4,nullptr));
            success &= static_cast<std::uint8_t>(reader->Read(&self->Triple[2],4,nullptr));
            break;
        default: success=0; break;
        }
        reader->Close_Micro_Chunk();
    }
    return success;
}
REIMPL_REPLACE(0x14044b770, leaf::Load_Optional_Settings_NE);

bool Object_Categories_Compatible_NE(void* first, void* second) {
    auto* a=static_cast<Object*>(first); auto* b=static_cast<Object*>(second);
    if(!a || !b) return false;
    const auto ca=a->Type->Category, cb=b->Type->Category;
    // GameObjectClass/IRootClass slot 2 (140395ac0): pointer(this,int32 interface id).
    using Query=void*(*)(void*,std::int32_t);
    void* ai=Slot<Query>(a,2)(a,1); void* bi=Slot<Query>(b,2)(b,1);
    if((!ai && !bi) || a->Disabled || b->Disabled) return false;
    if(ca==1) {
        if(!bi) return false;
        void* bo=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),b->OwnerId);
        void* ao=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),a->OwnerId);
        return !Flag_Table_Is_Clear_For_Entry(ao,bo);
    }
    if(cb==1) {
        if(!ai) return false;
        void* ao=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),a->OwnerId);
        void* bo=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),b->OwnerId);
        return !Flag_Table_Is_Clear_For_Entry(bo,ao);
    }
    if(a->Pair && (a->Pair->First==b || a->Pair->Second==b)) return false;
    if(b->Pair && (b->Pair->First==a || b->Pair->Second==a)) return false;
    if(ca==2) return cb==5;
    if(cb==2) return ca==5;
    if(ca==3) return static_cast<std::uint32_t>(cb)-5<=3;
    if(cb==3) return static_cast<std::uint32_t>(ca)-5<=3;
    if(ca==4) return static_cast<std::uint32_t>(cb)-5<=4;
    if(cb==4) return static_cast<std::uint32_t>(ca)-5<=4;
    return true;
}
REIMPL_REPLACE(0x140505020, leaf::Object_Categories_Compatible_NE);

void* Load_Collision_Object_NE(void* input) {
    auto* reader=static_cast<ChunkReaderClass*>(input);
    std::uint8_t success=static_cast<std::uint8_t>(reader->Open_Chunk())&1;
    success &= static_cast<std::uint8_t>(reader->Open_Micro_Chunk());
    std::int32_t type=0; success &= static_cast<std::uint8_t>(reader->Read(&type,4,nullptr));
    void* object=nullptr;
    using Create=void*(*)(void*,void*,std::int32_t);
    switch(type) {
    case 1: object=reimpl::original<void*(*)(void*,std::int32_t)>(0x140687db0)(nullptr,0); break;
    case 2: object=reimpl::original<Create>(0x140686de0)(nullptr,nullptr,0); break;
    case 3: object=reimpl::original<Create>(0x1406843b0)(nullptr,nullptr,0); break;
    case 4: object=Create_Moving_Collision_KN(nullptr,nullptr,0); break;
    default: return nullptr;
    }
    if(!object) return nullptr;
    success &= static_cast<std::uint8_t>(reader->Close_Micro_Chunk()); success &= static_cast<std::uint8_t>(reader->Close_Chunk());
    reader->Open_Chunk();
    std::uint8_t loaded=1;
    while(reader->Open_Chunk()) {
        // CollisionClass slot 14; 140680f20/140684a20/140687400 all bool(this,reader,uint8*).
        using Load=bool(*)(void*,void*,std::uint8_t*);
        if(!Slot<Load>(object,14)(object,input,&loaded)) loaded=0;
        reader->Close_Chunk();
    }
    if((loaded&success)!=0) { reader->Close_Chunk(); return object; }
    // CollisionClass slot 0: scalar deleting destructors 14067e210/140683570/1406864b0/140687a90.
    Slot<void*(*)(void*,std::uint32_t)>(object,0)(object,1);
    return nullptr;
}
REIMPL_REPLACE(0x1405c7b70, leaf::Load_Collision_Object_NE);

void* Insert_Light_Entry_NE(void* object,void* output,const void* entry){
 auto* map=static_cast<foundation::UInt32PointerMap*>(object);auto* out=static_cast<foundation::UInt32PointerResult*>(output);const auto* value=static_cast<const LightEntry*>(entry);
 if(auto* node=foundation::Find_UInt32_Pointer_Map(map,value->Key)){out->Node=node;out->Inserted=0;return output;}
 if(value->Light)Slot<std::uint32_t(*)(void*)>(value->Light,0)(value->Light);
 try{return Insert_Unsigned_Qword_NG(object,output,entry);}catch(...){
  if(value->Light)try{Slot<void(*)(void*)>(value->Light,1)(value->Light);}catch(...){}throw;
 }
}
REIMPL_REPLACE(0x140488af0, leaf::Insert_Light_Entry_NE);

void* Find_Preferred_Attachment_NE(void* object, void* target) {
    auto* self=static_cast<Object*>(object); auto* unit=static_cast<Object*>(target);
    if(!unit || !self->Attachments) return nullptr;
    // GameObjectClass slot 2, 140395ac0: Get_Interface(this,int32) -> pointer.
    void* behavior=Slot<void*(*)(void*,std::int32_t)>(unit,2)(unit,9);
    void* preference=behavior? ::leaf_dh::Attachment_Preference(behavior):nullptr;
    Attachment* selected=nullptr;
    if(!preference) {
        const float y=unit->Position.Y, x=unit->Position.X, z=unit->Type->Height+unit->Position.Z;
        auto* list=static_cast<AttachmentList*>(self->Attachments);
        if(!list) return nullptr;
        const auto count=list->Count;
        float best=-1.0f;
        for(std::int64_t i=0;i<count;++i) {
            auto* item=static_cast<AttachmentList*>(self->Attachments)->Data[i];
            if(!item || !item->Type || (item->Type->Kind==1 && 0.0f>=item->Health) || !item->Type->Enabled) continue;
            Vec3 out; auto* pos=static_cast<Vec3*>(Sample_Vec3_By_Index(item,&out));
            const float dy=y-pos->Y, dx=x-pos->X, dz=z-pos->Z;
            const float distance=(dy*dy+dx*dx)+dz*dz;
            if(best==-1.0f || distance<best) { best=distance; selected=item; }
        }
        return selected;
    }
    float best=(0x1.bc16d6p+59f), distance=(0x1.bc16d6p+59f);
    for(std::int32_t i=0;i<static_cast<AttachmentList*>(self->Attachments)->Count;++i) {
        auto* item=static_cast<AttachmentList*>(self->Attachments)->Data[i];
        auto* type=item->Type; // Original dereferences before its redundant null check.
        if(!type->Kind || (type->Kind==1 && 0.0f>=item->Health)) continue;
        const float score=leaf_dh::Attachment_Preference_Score(preference,type->Id);
        if(score==-1.0f) continue;
        if(best>score || best==score) {
            const float y=unit->Position.Y, x=unit->Position.X, z=unit->Type->Height+unit->Position.Z;
            Vec3 out; auto* pos=static_cast<Vec3*>(Get_Attachment_Position_BU(object,&out,i));
            const float dy=y-pos->Y, dx=x-pos->X, dz=z-pos->Z;
            const float next=best>score?(dx*dx+dy*dy)+dz*dz:(dy*dy+dx*dx)+dz*dz;
            if(best>score || distance>next) { selected=item; best=score; distance=next; }
        }
    }
    return selected;
}
REIMPL_REPLACE(0x140394610, leaf::Find_Preferred_Attachment_NE);

std::uintptr_t Position_UI_Component_NE(void* object, void* component, const float* offset, std::uint8_t hidden) {
    auto* self=static_cast<UIOwner*>(object); auto* item=static_cast<Component*>(component);
    if(!self->Dimensions) return 0;
    void* model=item->Model;
    void* anchor=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x2ca));
    if(!model || !anchor) return 0;
    const auto index=item->Index;
    if(index<0) return 0;
    float matrix[12]={1,0,0,0, 0,1,0,0, 0,0,1,0};
    const float scale=reimpl::original<float(*)(void*)>(0x14034c930)(anchor);
    // BaseComponentClass slot 10; all component subclasses use 14034c7a0: Vec3*(this,Vec3*).
    // Local occupies 0x10 bytes before matrix in the original frame.
    float position[4]; Slot<void*(*)(void*,void*)>(anchor,10)(anchor,position);
    const auto width=leaf_f::Get_Cached_Value_18(static_cast<leaf_f::CachedPairOwner*>(self->Dimensions));
    position[0]=position[0]+(static_cast<float>(width/2)*offset[0])*scale;
    const auto height=leaf_f::Get_Cached_Value_1C(static_cast<leaf_f::CachedPairOwner*>(self->Dimensions));
    position[1]=position[1]+(static_cast<float>(height/2)*offset[1])*scale;
    position[2]=7.0f;
    if(hidden) { position[1]+=2000.0f; position[2]=-1.0f; }
    leaf::Forward_Index_Flag_To_Sub_C8_Entry(model,index,true);
    matrix[3]=position[0]; matrix[7]=position[1]; matrix[11]=position[2];
    leaf::Store_Record_Via_Field_C8_R(model,index,matrix);
    // BaseComponentClass slot 15: 14034cda0 / ShellComponentClass 14034cdb0,
    // both consume (this,uint8); integer/residual RAX passes through (INDIRECT rule 5).
    return Slot<std::uintptr_t(*)(void*,std::uint8_t)>(component,15)(component,0);
}
REIMPL_REPLACE(0x1403dc870, leaf::Position_UI_Component_NE);

void* Next_Starbase_Type_NE(void* object, void* planet) {
    auto* unit=static_cast<Object*>(planet);
    StarbaseType* type=static_cast<StarbaseType*>(unit->Planet->BuiltType);
    const char* rebuilt_name=nullptr;
    if(type) type=type->Next;
    else {
        // PlanetaryBehaviorClass (GameObjectClass interface 3) slot 19,
        // 1404c3090 -> 1403956c0: pointer(this), owner-id record.
        auto* id=static_cast<OwnerId*>(Slot<void*(*)(void*)>(object,19)(object));
        auto* owner=static_cast<PlayerFaction*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),id->Id));
        if(!owner) return nullptr;
        void* faction=owner->Faction;
        game_stl::String name{}; game_stl::Construct_Empty(&name);
        std::memcpy(name.Buffer,"Rebel",5); name.Buffer[5]=0; name.Size=5;
        void* rebel=Find_Named_Element_Entry((&engine::factions::Primary()),&name);
        game_stl::Tidy(&name);
        const char* type_name;
        if(faction==rebel) type_name="Rebel_Star_Base_1";
        else {
            game_stl::Construct_Empty(&name);
            std::memcpy(name.Buffer,"Empire",6); name.Buffer[6]=0; name.Size=6;
            void* empire=Find_Named_Element_Entry((&engine::factions::Primary()),&name);
            game_stl::Tidy(&name);
            if(faction!=empire) return nullptr;
            type_name="Empire_Star_Base_1";
        }
        type=static_cast<StarbaseType*>(Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),type_name));rebuilt_name=type_name;
    }
    if(!type) return nullptr;
    std::int32_t level=0;
    auto* data=unit->Planet;
    if(unit->OwnerId!=-1) {
        // GameObjectClass slot 2, 140395ac0, pointer(this,int32).
        void* production=Slot<void*(*)(void*,std::int32_t)>(unit,2)(unit,6);
        if(!Production_Lists_Have_Type_Flag_CI(production,planet,0x5c)) {
            using Limit=std::int32_t(*)(void*,void*);
            if(data->BuiltId==-1) level=static_cast<std::uint32_t>(reimpl::original<Limit>(0x140372780)(unit->Type,planet))>=1?1:0;
            else if(data->Level!=5) {
                level=static_cast<std::int32_t>(static_cast<std::uint32_t>(data->Level)+1);
                if(level>reimpl::original<Limit>(0x140372780)(unit->Type,planet)) level=0;
            }
        }
    }
    if(rebuilt_name&&engine::development::Background()&&engine::development::Environment("EAW_FORK_AI_STARBASE_REBUILD")=="1"){std::uint32_t planet_id=0;std::memcpy(&planet_id,static_cast<const char*>(planet)+0x50,sizeof planet_id);std::fprintf(stderr,"Fork post-battle starbase candidate: planet=%u type=%s resolved=1 eligible=%u level=%d minimum=%d\n",planet_id,rebuilt_name,unsigned(type->MinimumLevel<=level),level,type->MinimumLevel);std::fflush(stderr);}
    return type->MinimumLevel<=level?type:nullptr;
}
REIMPL_REPLACE(0x1403f8fd0, leaf::Next_Starbase_Type_NE);

} // namespace leaf
namespace {
// LocomotorClass owner at +28; movement packet and type fields used by 14063db30.
struct Locomotor { std::uint8_t Pad[0x28]; Object* Unit; };
static_assert(offsetof(Locomotor,Unit)==0x28);
struct FlightPacket {
    std::uint8_t Pad00[0x14]; Vec3 Velocity;
    std::uint8_t Pad20[0x258]; Object* Target;
    float InnerRadius; float OuterRadius;
};
static_assert(offsetof(FlightPacket,Velocity)==0x14);
static_assert(offsetof(FlightPacket,Target)==0x278);
static_assert(offsetof(FlightPacket,InnerRadius)==0x280);
static_assert(offsetof(FlightPacket,OuterRadius)==0x284);
struct Mode { std::uint8_t Pad[0x338]; void* Terrain; };
static_assert(offsetof(Mode,Terrain)==0x338);
struct QueryObject { std::uint8_t Pad[0x50]; std::uint32_t Id; };
static_assert(offsetof(QueryObject,Id)==0x50);
float Root(float value) { return foundation::Square_Root(value); }
float Small_Cos(float angle) {
    std::uint32_t bits; std::memcpy(&bits,&angle,4);
    return (bits&0x7f800000)<=0x1d000000?1.0f:foundation::Cosine(angle);
}
float Small_Sin(float angle) {
    std::uint32_t bits; std::memcpy(&bits,&angle,4);
    return (bits&0x7f800000)<=0x1d000000?angle:foundation::Sine(angle);
}
} // namespace
namespace leaf {
bool Advance_Flying_Locomotor_NE(void* object) {
    auto* self=static_cast<Locomotor*>(object);
    Object* unit=self->Unit;
    auto* packet=static_cast<FlightPacket*>(unit->Movement);
    if(!packet) return true;
    Object* target=packet->Target;
    if(!target) {
        const Vec3 next{packet->Velocity.X+unit->Position.X,packet->Velocity.Y+unit->Position.Y,packet->Velocity.Z+unit->Position.Z};
        Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(unit),&next.X,0);
        return true;
    }
    float dx=target->Position.X-unit->Position.X, dy=target->Position.Y-unit->Position.Y;
    const float separation=Root(dy*dy+dx*dx);
    if(static_cast<double>(separation)>0.0) { const float inv=1.0f/separation; dx*=inv; dy=inv*dy; }
    const float original_y=packet->Velocity.Y, original_x=packet->Velocity.X;
    auto* mode=*engine::modes::Manager_Field<Mode*,0x38>();
    float x=unit->Position.X+original_x, y=unit->Position.Y+original_y;
    float height=Terrain_Bilinear_Height_CE(mode->Terrain,x,y);
    if(!(height>target->Position.Z)) height=target->Position.Z;
    for(int i=0;i<10;++i) {
        x+=original_x; y+=original_y;
        const float sample=Terrain_Bilinear_Height_CE(mode->Terrain,x,y);
        if(!(height>sample)) height=sample;
    }
    height+=self->Unit->Type->Altitude;
    const float desired=height-self->Unit->Position.Z;
    const float speed=collision::Collision_Type_Speed(self->Unit->Type,self->Unit);
    float vertical=-speed;
    if(!(vertical>desired)) vertical=(speed<desired)?speed:desired;
    if(0.0f>vertical) {
        auto* type=self->Unit->Type;
        float scale=type->LoweringScale-type->Altitude;
        if(!(scale>1.0f)) scale=1.0f;
        vertical=(-(height-self->Unit->Position.Z)/scale)*vertical;
    }
    float vx=original_x, vy=original_y;
    const float length=Root(vy*vy+vx*vx);
    if(static_cast<double>(length)>0.0) { const float inv=1.0f/length; vx*=inv; vy=inv*vy; }
    // Scratch at rbp-70 has 0x20 bytes before the next local, not just the three result floats.
    float scratch[8]; Vec3 zero{0,0,0}; Vec3 direction;
    if(packet->InnerRadius>separation) {
        direction={-dx,-dy,vertical}; Direction_To_Euler_BV(scratch,&zero,&direction);
    } else {
        if(separation>packet->OuterRadius) direction={dx,dy,vertical};
        else {
            if(vx*dy-vy*dx>0.0f) dx=-dx; else dy=-dy;
            direction={dy,dx,vertical};
        }
        Direction_To_Euler_BV(scratch,&zero,&direction);
    }
    const Vec3 target_angles{scratch[0],scratch[1],scratch[2]};
    float heading=Scaled_Field_38C_By_Mode(self->Unit->Type);
    float pitch=::leaf::Scaled_Field_3A0_By_Mode(self->Unit->Type);
    Vec3 angles{0,0,0};
    Advance_Banked_Angles_LB(object,&self->Unit->Angles.X,&target_angles.X,&heading,&pitch,&angles.X,false);
    // 1408007dc=pi, 1408007d4=2, 1408007f4=360; keep the original multiply/divide order.
    const float factor=((0x1.921fb6p+1f)* (2.0f))/ (360.0f);
    const float pitch_radians=factor*(-angles.Y);
    const float cp=Small_Cos(pitch_radians);
    const float heading_radians=factor*angles.Z;
    const float sh=Small_Sin(heading_radians);
    const float ch=Small_Cos(heading_radians);
    const float sp=Small_Sin(pitch_radians);
    float step_z=sp*speed, step_y=(sh*cp)*speed, step_x=(ch*cp)*speed;
    Vec3 next{step_x+self->Unit->Position.X,step_y+self->Unit->Position.Y,step_z+self->Unit->Position.Z};
    for(int attempt=0;;) {
        // GameModeClass slot 63: base 14035e390, land 1403b8020, space 1404d7780.
        // All return the 24-byte bounds output pointer (self,float*).
        auto* bounds=Slot<float*(*)(void*,float*)>(mode,63)(mode,scratch);
        float ground=0.0f;
        if(!(std::fabs(next.X-bounds[0])>bounds[3]) && !(std::fabs(next.Y-bounds[1])>bounds[4]) && !(std::fabs(next.Z-bounds[2])>bounds[5]))
            ground=Terrain_Bilinear_Height_CE(mode->Terrain,next.X,next.Y);
        unit=self->Unit;
        ground+=unit->Type->Altitude;
        if(!(ground>next.Z)) break;
        step_y=next.Y-unit->Position.Y; step_x=next.X-unit->Position.X; step_z=ground-unit->Position.Z;
        const float magnitude=Root((step_x*step_x+step_y*step_y)+step_z*step_z);
        if(magnitude>0.0f) { const float inv=1.0f/magnitude; step_y*=inv; step_x=inv*step_x; step_z*=inv; }
        unit=self->Unit; ++attempt;
        step_x*=speed; step_y*=speed; step_z*=speed;
        next={step_x+unit->Position.X,step_y+unit->Position.Y,step_z+unit->Position.Z};
        if(attempt>=3) break;
    }
    float euler[4]; Direction_To_Euler_BV(euler,&self->Unit->Position,&next);
    packet->Velocity={step_x,step_y,step_z};
    const Vec3 final_angles{angles.X,euler[1],euler[2]};
    Set_Object_Position_Pair(self->Unit,&final_angles.X);
    Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(self->Unit),&next.X,0);
    return true;
}
REIMPL_REPLACE(0x14063db30, leaf::Advance_Flying_Locomotor_NE);

bool Expand_Query_Rectangle_NE() {
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // GameModeClass slot 71: base/galactic 14017d070, space 1403b8070, land 1403b8080;
    // pointer(this), with no further parameters.
    void* system=Slot<void*(*)(void*)>(mode,71)(mode);
    if(!system) return false;
    void* query=::leaf::Find_Element_By_Key_Int_20_Entry(system,0x10);
    if(!query) return false;
    const float height=collision::Collision_Object_Height(engine::pathfinding::Query().Object);
    constexpr std::int32_t max_extent=20; // 0x140a44440
    auto& x=engine::pathfinding::Search().Bounds[0];
    auto& y=engine::pathfinding::Search().Bounds[1];
    auto& width=engine::pathfinding::Search().Bounds[2];
    auto& depth=engine::pathfinding::Search().Bounds[3];
    // Constructor 14020d080 copies two floats per input; each output has 0x20 bytes.
    auto test=[&](float ax,float ay,float bx,float by,bool horizontal) {
        const float dz=0.0f;
        const float dx=bx-ax,dy=by-ay;
        const float radius=Root((dx*dx+dy*dy)+dz*dz)*0.5f;
        const float center[2]={(bx+ax)*0.5f,(by+ay)*0.5f};
        const float extent[2]={radius,height};
        const float third[2]={horizontal?0.0f:1.0f,horizontal?1.0f:0.0f};
        const float fourth[2]={horizontal?-1.0f:0.0f,horizontal?0.0f:1.0f};
        float shape[8]; Construct_Four_Pairs_BS(shape,center,extent,third,fourth);
        auto* source=static_cast<QueryObject*>(engine::pathfinding::Query().Object);
        // 1405d7ae0 forwards r8d/r9d to 1406b2fb0; preserve all four arguments.
        return static_cast<std::uint32_t>(reimpl::original<std::uint64_t(*)(void*,void*,std::uint32_t,std::uint32_t)>(0x1405d7ae0)(query,shape,source->Id,0x3fffff))!=0;
    };
    for(;;) {
        if(depth>=max_extent && width>=max_extent) return true;
        const std::int32_t right=static_cast<std::int32_t>(static_cast<std::uint32_t>(width)-1+static_cast<std::uint32_t>(x));
        const std::int32_t bottom=static_cast<std::int32_t>(static_cast<std::uint32_t>(depth)-1+static_cast<std::uint32_t>(y));
        const float sx=engine::modes::Terrain_Grid().Cell_Width,sy=engine::modes::Terrain_Grid().Cell_Height;
        const float x0=static_cast<float>(x)*sx+-10.0f, y0=static_cast<float>(y)*sy+-10.0f;
        const float x1=static_cast<float>(right)*sx+10.0f, y1=static_cast<float>(bottom)*sy+10.0f;
        if(test(x0,y0,x1,y0,false) && y>0 && depth<max_extent) { --y; ++depth; continue; }
        // Original tests x against the Y grid count here; it also only grows depth.
        if(test(x0,y1,x1,y1,false) && x<engine::modes::Terrain_Grid().Height-1 && depth<max_extent) { ++depth; continue; }
        if(test(x0,y0,x0,y1,true) && x>0 && width<max_extent) { --x; ++width; continue; }
        // Original grows width without advancing x on the right edge.
        if(test(x1,y0,x1,y1,true) && x<engine::modes::Terrain_Grid().Width-1 && width<max_extent) { ++width; continue; }
        return true;
    }
}
REIMPL_REPLACE(0x14067cf20, leaf::Expand_Query_Rectangle_NE);
} // namespace leaf
