#include "game/behaviors/perception_access.hpp"
#include "game/statics/static_templates.hpp"
#include "game/lua/script/weighted_type_list.hpp"
#include <cmath>
#include <stdexcept>
#include "game/camera/motion_runtime.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/render/window_state.hpp"
#include "game/render/device_state.hpp"
// Recovery group ni. Original routine names are unknown unless RTTI names them.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ni/leaf_api_ni.hpp"
#include "game/ai/execution_path_matrix.hpp"
#include "game/leaf/leaf_je/leaf_api_je.hpp"
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "game/leaf/leaf_mu/leaf_api_mu.hpp"
#include "game/leaf/leaf_nc/leaf_api_nc.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_ip/leaf_api_ip.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/statics/msvc_stl.hpp"
#include <windows.h>
#include <d3d9.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>
#include <utility>
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_md/leaf_api_md.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/foundation/root_class.hpp"

namespace {
struct EnumerationArray { unsigned char Pad[0x14]; std::uint32_t Count; };
static_assert(offsetof(EnumerationArray, Count)==0x14);
struct AdapterRecord { std::uint32_t Index; unsigned char Pad[0x45c]; EnumerationArray* Devices; };
static_assert(offsetof(AdapterRecord, Index)==0);
static_assert(offsetof(AdapterRecord, Devices)==0x460);
struct DeviceRecord { unsigned char Pad[4]; std::int32_t Kind; unsigned char Pad8[0x130]; EnumerationArray* Modes; };
static_assert(offsetof(DeviceRecord, Kind)==4);
static_assert(offsetof(DeviceRecord, Modes)==0x138);
struct DisplayRecord { unsigned char Pad[4]; std::int32_t Kind; std::uint32_t Format; std::uint32_t BackFormat; bool Windowed; unsigned char Pad11[7]; EnumerationArray* Depth; EnumerationArray* Multisample; unsigned char Pad28[0x10]; EnumerationArray* Vertex; EnumerationArray* Interval; };
static_assert(offsetof(DisplayRecord, Kind)==4);
static_assert(offsetof(DisplayRecord, Format)==8);
static_assert(offsetof(DisplayRecord, BackFormat)==0xc);
static_assert(offsetof(DisplayRecord, Windowed)==0x10);
static_assert(offsetof(DisplayRecord, Depth)==0x18);
static_assert(offsetof(DisplayRecord, Multisample)==0x20);
static_assert(offsetof(DisplayRecord, Vertex)==0x38);
static_assert(offsetof(DisplayRecord, Interval)==0x40);
// Audio stream list, evidenced by the AIL imports in 0x14022c550.
struct StreamRecord { unsigned char Pad[8]; void* Stream; float Volume, Target, Rate, Pan; };
static_assert(offsetof(StreamRecord, Stream)==8);
static_assert(offsetof(StreamRecord, Volume)==0x10);
static_assert(offsetof(StreamRecord, Target)==0x14);
static_assert(offsetof(StreamRecord, Rate)==0x18);
static_assert(offsetof(StreamRecord, Pan)==0x1c);
struct StreamNode { StreamNode* Next; StreamNode* Previous; StreamRecord* Value; };
static_assert(offsetof(StreamNode, Next)==0);
static_assert(offsetof(StreamNode, Previous)==8);
static_assert(offsetof(StreamNode, Value)==0x10);
struct StreamOwner { void* Table; unsigned char Pad8[4]; std::int32_t Disabled; std::uint32_t LastTick; unsigned char Pad14[4]; StreamNode* Head; std::uint64_t Size; std::int32_t Count; };
static_assert(offsetof(StreamOwner, Table)==0);
static_assert(offsetof(StreamOwner, Disabled)==0xc);
static_assert(offsetof(StreamOwner, LastTick)==0x10);
static_assert(offsetof(StreamOwner, Head)==0x18);
static_assert(offsetof(StreamOwner, Size)==0x20);
static_assert(offsetof(StreamOwner, Count)==0x28);
// AIExecutionPathFinderClass and its Galactic/Land subclasses: constructors
// 0x140690bf0 / 0x140524c10 establish these members.
struct PathRecord { void* Node; std::uint32_t Weight; std::uint32_t Padding; };
static_assert(sizeof(PathRecord)==0x10);
static_assert(offsetof(PathRecord, Weight)==8);
struct PathFinder { void** VTable; PathRecord* First; PathRecord* Last; unsigned char Pad18[0x10]; std::uint32_t* Distance; std::int32_t* Predecessor; };
static_assert(offsetof(PathFinder, First)==8);
static_assert(offsetof(PathFinder, Last)==0x10);
static_assert(offsetof(PathFinder, Distance)==0x28);
static_assert(offsetof(PathFinder, Predecessor)==0x30);
struct RegionTarget { unsigned char Pad[0x18]; std::int32_t Token; float Position[3]; unsigned char Pad28[8]; void* Reachability; };
static_assert(offsetof(RegionTarget, Token)==0x18);
static_assert(offsetof(RegionTarget, Position)==0x1c);
static_assert(offsetof(RegionTarget, Reachability)==0x30);
struct ModeState { unsigned char Pad[0x14]; float Modifier; void* Objects; };
static_assert(offsetof(ModeState, Modifier)==0x14);
static_assert(offsetof(ModeState, Objects)==0x18);
struct Successor { unsigned char Pad[0x18]; void* Value; };
static_assert(offsetof(Successor, Value)==0x18);
struct ModeSelection { std::uint32_t Id; std::int32_t LandIndex, SpaceIndex; };
static_assert(offsetof(ModeSelection, Id)==0);
static_assert(offsetof(ModeSelection, LandIndex)==4);
static_assert(offsetof(ModeSelection, SpaceIndex)==8);
struct ModifierType { unsigned char Pad[0x76]; bool Enabled; unsigned char Pad77[0x1f94-0x77]; float Amount; };
static_assert(offsetof(ModifierType, Enabled)==0x76);
static_assert(offsetof(ModifierType, Amount)==0x1f94);
struct ModifierObject { unsigned char Pad[0x280]; ModifierType* Type; };
static_assert(offsetof(ModifierObject, Type)==0x280);
struct ModifierNode { unsigned char Pad[8]; ModifierNode* Next; unsigned char Pad10[8]; ModifierObject* Object; };
static_assert(offsetof(ModifierNode, Next)==8);
static_assert(offsetof(ModifierNode, Object)==0x18);
struct ModifierList { unsigned char Pad[0x10]; ModifierNode* First; unsigned char Pad18[0x18]; std::int32_t Count; unsigned char Pad34[4]; std::int32_t CursorIndex; unsigned char Pad3c[4]; ModifierNode* Cursor; };
static_assert(offsetof(ModifierList, First)==0x10);
static_assert(offsetof(ModifierList, Count)==0x30);
static_assert(offsetof(ModifierList, CursorIndex)==0x38);
static_assert(offsetof(ModifierList, Cursor)==0x40);
}
namespace leaf {


bool Any_File_Newer_NI(const char* directory, const char* target, const char* pattern) {
    WIN32_FIND_DATAA data;
    using FindFirst=HANDLE (WINAPI *)(LPCSTR,LPWIN32_FIND_DATAA);
    using FindNext=BOOL (WINAPI *)(HANDLE,LPWIN32_FIND_DATAA);
    HANDLE search=(*reimpl::at<FindFirst>(reimpl::Import::KERNEL32_FindFirstFileA))(target,&data);
    if (search==INVALID_HANDLE_VALUE) return true;
    std::uint64_t timestamp;
    std::memcpy(&timestamp,&data.ftLastWriteTime,sizeof timestamp);
    // The original leaks both search handles, including on early success.
    char base[0x110];
    std::memset(base,0,0x104);
    std::strcpy(base,directory);
    const auto n=std::strlen(directory);
    if (base[n-1]=='.' || base[n-1]!='\\') std::strcat(base,"\\");
    char query[0x110];
    std::strcpy(query,base); std::strcat(query,pattern);
    search=(*reimpl::at<FindFirst>(reimpl::Import::KERNEL32_FindFirstFileA))(query,&data);
    while (search!=INVALID_HANDLE_VALUE) {
        char filename[0x110];
        std::strcpy(filename,base); std::strcat(filename,data.cFileName);
        std::uint64_t current;
        std::memcpy(&current,&data.ftLastWriteTime,sizeof current);
        if (current>timestamp) return true;
        if (!(*reimpl::at<FindNext>(reimpl::Import::KERNEL32_FindNextFileA))(search,&data)) search=INVALID_HANDLE_VALUE;
    }
    return false;
}
REIMPL_REPLACE(0x1401bdf70, leaf::Any_File_Newer_NI);



void Recompute_Mode_Modifier_NI(void* self) {
    auto* mode=static_cast<ModeState*>(self);
    mode->Modifier=1.0f;
    auto* manager=engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>();
    auto* successor=static_cast<Successor*>(leaf_c::Item_After_Match(manager,self));
    void* value=successor->Value;
    if (!value) return;
    auto kind=static_cast<game::GameModeClass*>(self)->Get_Sub_Mode_Type();
    ModeSelection* selection;
    if (kind==game::SubGameModeType::Land) selection=static_cast<ModeSelection*>(Get_Head_If_Count_Entry(value));
    else {
        kind=static_cast<game::GameModeClass*>(self)->Get_Sub_Mode_Type();
        if (kind!=game::SubGameModeType::Space) return;
        selection=static_cast<ModeSelection*>(Get_Item_470_If_Count_Positive_Entry(value));
    }
    if (!selection) return;
    reimpl::original<void* (*)(leaf_c::PointerArrayOwner*,void*,std::uint32_t)>(0x14028aa50)(manager,self,selection->Id);
    kind=static_cast<game::GameModeClass*>(self)->Get_Sub_Mode_Type();
    auto* list=static_cast<ModifierList*>(Record72_At_Index_Entry(mode->Objects,kind==game::SubGameModeType::Land ? selection->LandIndex : selection->SpaceIndex));
    float sum=1.0f;
    auto* cursor=list->Cursor;
    auto index=list->CursorIndex;
    const auto count=list->Count;
    for (std::int32_t i=0;i<count;++i) {
        if (i==index+1) { ++index; list->CursorIndex=index; cursor=cursor->Next; list->Cursor=cursor; }
        else if (i!=index) {
            cursor=list->First; index=0; list->Cursor=cursor; list->CursorIndex=0;
            while (index<i) { cursor=cursor->Next; ++index; list->Cursor=cursor; list->CursorIndex=index; }
        }
        auto* object=cursor->Object;
        // Preserve the original null-object fallback (absolute 0x298).
        auto* type=object ? object->Type : *reinterpret_cast<ModifierType**>(std::uintptr_t{0x298});
        if (type->Enabled) sum=sum+type->Amount;
    }
    float result;
    if (count>0 && sum<0.25f) result=0.25f;
    else result=1.0f<sum ? 1.0f : sum; // MINSS returns the second operand on unordered.
    mode->Modifier=result;
}
REIMPL_REPLACE(0x14035cd90, leaf::Recompute_Mode_Modifier_NI);

void Build_Execution_Paths_NI(void* self) {
    auto* path=static_cast<PathFinder*>(self);
    auto size=[&] { return static_cast<std::int32_t>(path->Last-path->First); };
    const auto count=size();
    // AIExecutionPathFinderClass slots 2/3. Galactic implementations
    // 0x140693c30 / 0x140693db0, land 0x140694010 / 0x1406940e0:
    // integer arguments (this, from, to) / (this, index), integer RAX.
    using Weight=std::uintptr_t (*)(void*,std::int32_t);
    using Edge=std::uintptr_t (*)(void*,std::int32_t,std::int32_t);
    for (std::int32_t i=0;i<size();++i) {
        auto* first=path->First;
        first[i].Weight=static_cast<std::uint32_t>(reinterpret_cast<Weight>(path->VTable[3])(self,i))/100;
    }
    std::int32_t row=0;
    for (std::int32_t i=0;i<size();++i) {
        for (std::int32_t j=0;j<size();++j) {
            const auto cell=static_cast<std::int64_t>(row)+j;
            if (i==j) { path->Distance[cell]=0; path->Predecessor[cell]=-1; }
            else {
                auto weight=static_cast<std::uint32_t>(reinterpret_cast<Edge>(path->VTable[2])(self,i,j));
                path->Distance[cell]=weight;
                path->Predecessor[cell]=weight==0xffffffffU ? -1 : i;
            }
        }
        row=static_cast<std::int32_t>(static_cast<std::uint32_t>(row)+static_cast<std::uint32_t>(count));
    }
    engine::ai::Resolve_Execution_Paths(path->Distance,path->Predecessor,count);
}
REIMPL_REPLACE(0x1406913e0, leaf::Build_Execution_Paths_NI);

std::uint32_t TacticalRegionAITargetLocationClass_Load_NI(void* self, ChunkReaderClass* reader) {
    auto* target=static_cast<RegionTarget*>(self);
    game_stl::String name;
    game_stl::Construct_Empty(&name);
    std::uint8_t success=1;
    while (reader->Open_Chunk()) {
        const auto id=reader->Cur_Chunk_Id();
        if (id==4) {
            void* storage=game_stl::Game_New(0x308);
            void* reachability=storage ? ZoneReachabilityClass_Construct_MU(storage,self) : nullptr;
            target->Reachability=reachability;
            success &= static_cast<std::uint8_t>(Load_Target_State_NC(reachability,reader));
        } else if (id==0) {
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 1: {
                    std::uint64_t saved=0;
                    success &= static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));
                    foundation::register_saved_identity(saved,reinterpret_cast<std::uint64_t>(self));
                    break;
                }
                case 2: reader->Read_String(reinterpret_cast<std::string*>(&name),nullptr); break;
                case 3: reader->Read(target->Position,12,nullptr); break;
                default: success=0; break;
                }
                reader->Close_Micro_Chunk();
            }
        } else success=0;
        reader->Close_Chunk();
    }
    // EnumConversionClass<PerceptionTokenType>, slot 4, 0x1401dc260.
    auto* tokens=*reinterpret_cast<game::EnumConversionClass<std::int32_t>**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
    const auto result=static_cast<std::uint8_t>(tokens->String_To_Enum(&name,&target->Token)) & success;
    game_stl::Tidy(&name);
    return result;
}
REIMPL_REPLACE(0x140725580, leaf::TacticalRegionAITargetLocationClass_Load_NI);
}

namespace {
// TextureClass (271bb0) and alLensFlare (7ab650) both inherit the
// reference-count interface: slots 0/1, 1f92b0/1f92c0, uint32(this).
std::uint32_t Reference_NI(void* object, std::size_t slot) {
    using Fn=std::uint32_t (*)(void*);
    return (*reinterpret_cast<Fn* const*>(object))[slot](object);
}
struct SortString { std::uint32_t Tag; std::uint32_t Padding; game_stl::String Text; };
static_assert(sizeof(SortString)==0x28);
static_assert(offsetof(SortString, Tag)==0);
static_assert(offsetof(SortString, Text)==8);
struct SortTree { void* Head; std::uint64_t Size; };
static_assert(sizeof(SortTree)==0x10);
static_assert(offsetof(SortTree, Head)==0);
static_assert(offsetof(SortTree, Size)==8);
// 0x1a8-byte UI sort record; TextureClass at +28 is set by 14010ab40.
struct SortRecord {
    void* Object;
    game_stl::WString Name;
    void* Texture;
    std::uint32_t Values[4];
    SortString Strings[3];
    std::uint32_t PointerTag; std::uint32_t PaddingBc;
    game_stl::Vector<void*> Pointers;
    game_stl::Vector<game_stl::String> TextVectors[2];
    SortTree Trees[4];
    game_stl::Vector<void*> Pairs;
    game_stl::Vector<void*> FinalVectors[3];
};
static_assert(sizeof(SortRecord)==0x1a8);
static_assert(offsetof(SortRecord,Object)==0);
static_assert(offsetof(SortRecord,Name)==8);
static_assert(offsetof(SortRecord,Texture)==0x28);
static_assert(offsetof(SortRecord,Values)==0x30);
static_assert(offsetof(SortRecord,Strings)==0x40);
static_assert(offsetof(SortRecord,PointerTag)==0xb8);
static_assert(offsetof(SortRecord,Pointers)==0xc0);
static_assert(offsetof(SortRecord,TextVectors)==0xd8);
static_assert(offsetof(SortRecord,Trees)==0x108);
static_assert(offsetof(SortRecord,Pairs)==0x148);
static_assert(offsetof(SortRecord,FinalVectors)==0x160);
template<class T> void Move_Storage_NI(game_stl::Vector<T>& dest, game_stl::Vector<T>& source, std::uint64_t stride) {
    if (&dest==&source) return;
    if (dest.First) {
        const auto bytes=(reinterpret_cast<std::uintptr_t>(dest.End)-reinterpret_cast<std::uintptr_t>(dest.First)) & ~(stride-1);
        game_stl::Deallocate_Bytes(dest.First,bytes);
        dest={};
    }
    dest=source; source={};
}
float Unsigned_Float_NI(std::uint64_t value) {
    if (static_cast<std::int64_t>(value)>=0) return static_cast<float>(static_cast<std::int64_t>(value));
    float half=static_cast<float>(static_cast<std::int64_t>((value>>1)|(value&1)));
    return half+half;
}
}
namespace leaf {
void* Move_Sort_Records_Backward_NI(void* begin, void* end, void* outputEnd) {
    auto* first=static_cast<SortRecord*>(begin);
    auto* source=static_cast<SortRecord*>(end);
    auto* output=static_cast<SortRecord*>(outputEnd);
    while (source!=first) {
        --source; --output;
        output->Object=source->Object;
        if (&output->Name!=&source->Name) {
            game_stl::Tidy(&output->Name);
            output->Name=source->Name;
            source->Name.Size=0; source->Name.Capacity=7; source->Name.Buffer[0]=0;
        }
        if (output->Texture!=source->Texture) {
            if (output->Texture) Reference_NI(output->Texture,1);
            output->Texture=source->Texture;
            if (output->Texture) Reference_NI(output->Texture,0);
        }
        for (unsigned i=0;i<4;++i) output->Values[i]=source->Values[i];
        output->Strings[0].Tag=source->Strings[0].Tag;
        for (unsigned i=0;i<3;++i) {
            Move_Assign_String_KX_Entry(&output->Strings[i].Text,&source->Strings[i].Text);
            if (i<2) output->Strings[i+1].Tag=source->Strings[i+1].Tag;
        }

        output->PointerTag=source->PointerTag;
        Move_Storage_NI(output->Pointers,source->Pointers,8);
        for (unsigned i=0;i<2;++i) {
            auto& dest=output->TextVectors[i]; auto& src=source->TextVectors[i];
            if (&dest!=&src) { Tidy_Vector_Of_Strings_IY(&dest); dest=src; src={}; }
        }
        for (unsigned i=0;i<4;++i) {
            auto& dest=output->Trees[i]; auto& src=source->Trees[i];
            if (&dest!=&src) {
                reimpl::original<void (*)(void*)>(0x14010f4e0)(&dest);
                std::swap(dest.Head,src.Head); std::swap(dest.Size,src.Size);
            }
        }
        Move_Pair_Vector_CK(&output->Pairs,&source->Pairs);
        for (unsigned i=0;i<3;++i) Move_Storage_NI(output->FinalVectors[i],source->FinalVectors[i],16);
    }
    return output;
}
REIMPL_REPLACE(0x14010d0a0, leaf::Move_Sort_Records_Backward_NI);

void* Insert_Flare_NI(void* self, void* result, const void* pair) {
    auto* map=static_cast<foundation::IdentityMap*>(self);
    auto* out=static_cast<foundation::IdentityInsertResult*>(result);
    auto* input=static_cast<const std::uint64_t*>(pair);
    auto* node=static_cast<foundation::IdentityNode*>(game_stl::Game_New(0x20));
    node->key=input[0]; node->value=0;
    try {
    if (input[1]) Reference_NI(reinterpret_cast<void*>(input[1]),0);node->value=input[1];
    const auto hash=static_cast<std::uint64_t>(Hash_String_To_Seed_MD_Entry(self,&node->key));
    auto locate=[&](foundation::IdentityNode*& before,foundation::IdentityNode*& duplicate) {
        auto& bucket=map->buckets[hash & map->mask];
        auto* cursor=bucket.last;
        duplicate=nullptr;
        if (cursor==map->sentinel) { before=cursor; return; }
        while (node->key<cursor->key) {
            if (cursor==bucket.first) { before=cursor; return; }
            cursor=cursor->previous;
        }
        before=cursor->next;
        if (cursor->key>=node->key) duplicate=cursor;
    };
    foundation::IdentityNode* before;
    foundation::IdentityNode* duplicate;
    locate(before,duplicate);
    if (duplicate) {
        out->node=duplicate; out->inserted=false;
        auto value=node->value;node->value=0;if(value)Reference_NI(reinterpret_cast<void*>(value),1);
        game_stl::Game_Delete(node,0x20);
        return out;
    }
    if (map->count==0x7ffffffffffffffULL) {
        throw std::length_error("Lens flare hash size exceeded");
    }
    auto buckets=map->bucket_count;
    if (Unsigned_Float_NI(map->count+1)/Unsigned_Float_NI(buckets)>map->maximum_load) {
        float required=std::ceil(Unsigned_Float_NI(map->count+1)/map->maximum_load);
        std::uint64_t extra=0;
        if (required>=9223372036854775808.0f) {
            required=required-9223372036854775808.0f;
            if (required<9223372036854775808.0f) extra=0x8000000000000000ULL;
        }
        auto minimum=static_cast<std::uint64_t>(_mm_cvttss_si64(_mm_set_ss(required)))+extra;
        if (minimum<8) minimum=8;
        if (buckets<minimum) {
            if (buckets<0x200 && buckets*8>=minimum) buckets*=8;
            else buckets=minimum;
        }
        Rehash_String_Seed_MD(self,buckets);
        locate(before,duplicate);
    }
    auto* previous=before->previous;
    ++map->count; node->next=before; node->previous=previous;
    previous->next=node; before->previous=node;
    auto& bucket=map->buckets[hash & map->mask];
    if (bucket.first==map->sentinel) bucket.first=bucket.last=node;
    else if (bucket.first==before) bucket.first=node;
    else if (bucket.last==previous) bucket.last=node;
    out->node=node; out->inserted=true;
    return out;
    }catch(...){if(node->value)try{Reference_NI(reinterpret_cast<void*>(node->value),1);}catch(...){}game_stl::Game_Delete(node,0x20);throw;}
}
REIMPL_REPLACE(0x1404829b0, leaf::Insert_Flare_NI);
}

#include "game/collision/collision_common.hpp"

namespace {
// GameObjectClass's owner index and special-interface marker.
struct UnitFields { unsigned char Pad[0x58]; std::int32_t Owner; unsigned char Pad5c[0x344-0x5c]; std::uint8_t Special; };
static_assert(offsetof(UnitFields,Owner)==0x58);
static_assert(offsetof(UnitFields,Special)==0x344);
struct PlayerFlags { unsigned char Pad[0x108]; bool Disabled; };
static_assert(offsetof(PlayerFlags,Disabled)==0x108);
struct PlayerFields { unsigned char Pad[0x48]; std::int32_t Index; std::int32_t Id; unsigned char Pad50[0x12]; bool Special; unsigned char Pad63[5]; PlayerFlags* Flags; };
static_assert(offsetof(PlayerFields,Index)==0x48);
static_assert(offsetof(PlayerFields,Id)==0x4c);
static_assert(offsetof(PlayerFields,Special)==0x62);
static_assert(offsetof(PlayerFields,Flags)==0x68);
struct TypeMasks { unsigned char Pad[0x1648]; std::uint64_t Mask; };
static_assert(offsetof(TypeMasks,Mask)==0x1648);
struct GridMembership { unsigned char Pad[0x10]; IRootClass* Object; };
static_assert(offsetof(GridMembership,Object)==0x10);
struct GridNode { unsigned char Pad[8]; GridNode* Next; unsigned char Pad10[8]; GridMembership* Member; };
static_assert(offsetof(GridNode,Next)==8);
static_assert(offsetof(GridNode,Member)==0x18);
struct GridList { unsigned char Pad[8]; GridNode Sentinel; };
static_assert(offsetof(GridList,Sentinel)==8);
struct GridLayer { GridList** Cells; std::uint64_t Unused[2]; };
static_assert(sizeof(GridLayer)==0x18);
static_assert(offsetof(GridLayer,Cells)==0);
struct UnitGrid { unsigned char Pad[0x10]; GridList** Cells; unsigned char Pad18[0x28]; GridLayer* Layers; unsigned char Pad48[0x68]; std::int32_t Width; };
static_assert(offsetof(UnitGrid,Cells)==0x10);
static_assert(offsetof(UnitGrid,Layers)==0x40);
static_assert(offsetof(UnitGrid,Width)==0xb0);
struct PointerArray { unsigned char Pad[8]; void** Items; std::int32_t Count; };
static_assert(offsetof(PointerArray,Items)==8);
static_assert(offsetof(PointerArray,Count)==0x10);
struct EvaluationManager { unsigned char Pad[0x40]; void* Perception; };
static_assert(offsetof(EvaluationManager,Perception)==0x40);
struct EvaluationContext { unsigned char Pad[0x58]; EvaluationManager* Manager; };
static_assert(offsetof(EvaluationContext,Manager)==0x58);
struct PlayerEvaluator { unsigned char Pad[0x98]; PlayerFields* Player; };
static_assert(offsetof(PlayerEvaluator,Player)==0x98);
struct TargetVector { game::AITargetLocationClass** First; game::AITargetLocationClass** Last; };
static_assert(offsetof(TargetVector,First)==0);
static_assert(offsetof(TargetVector,Last)==8);
struct TargetObjects { unsigned char Pad[0xc8]; IRootClass** Objects; std::int32_t Count; };
static_assert(offsetof(TargetObjects,Objects)==0xc8);
static_assert(offsetof(TargetObjects,Count)==0xd0);
struct FacingType { unsigned char Pad[0xf8]; game_stl::String Name; };
static_assert(offsetof(FacingType,Name)==0xf8);
struct FacingObject { unsigned char Pad[0x8c]; float Heading; unsigned char Pad90[0x208]; FacingType* Type; };
static_assert(offsetof(FacingObject,Heading)==0x8c);
static_assert(offsetof(FacingObject,Type)==0x298);
struct FacingOwner { unsigned char Pad[0x38]; IRootClass** Units; std::int32_t Count; };
static_assert(offsetof(FacingOwner,Units)==0x38);
static_assert(offsetof(FacingOwner,Count)==0x40);
struct ActiveModeFields { unsigned char Pad[0x18]; void* Objects; };
static_assert(offsetof(ActiveModeFields,Objects)==0x18);
}
namespace leaf {
std::uint32_t Match_Grid_Units_NI(void* self, std::int32_t x, std::int32_t y, void* selector, void* player, std::uint8_t flag, void* excluded) {
    auto* grid=static_cast<UnitGrid*>(self);
    std::uint32_t matches=0;
    auto scan=[&](GridList* list,bool specialPass) {
        for (auto* node=list->Sentinel.Next;node!=&list->Sentinel;node=node->Next) {
            auto* root=node->Member->Object;
            auto* unit=reinterpret_cast<UnitFields*>(root);
            // GameObjectClass / IRootClass slot 2, interface 18 is obstacle.
            if (specialPass && unit->Special==0xff) continue;
            if (unit->Special!=0xff) {
                void* obstacle=root->Get_Interface(0x12);
                auto status=static_cast<std::uint8_t>(engine::behaviors::Byte_Table_Lookup_Or_One(obstacle,player));
                if (specialPass ? status==0 : status!=0) continue;
            }
            if (root==excluded) continue;
            auto* owner=static_cast<PlayerFields*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),unit->Owner));
            if (!owner || (owner->Flags && owner->Flags->Disabled)) continue;
            if (static_cast<std::uint8_t>(Flag_Table_Is_Clear_For_Entry(owner,player))!=flag) continue;
            std::int32_t i=0;
            while (i<static_cast<std::int32_t>(statics::Vector_Size_Divided<0x28,0x28>(static_cast<const std::uint8_t*>(selector)))) {
                bool mask=engine::lua::Weighted_Type_List_Is_Special(selector,i);
                bool matched;
                if (mask) {
                    auto bits=reinterpret_cast<std::uint64_t>(statics::Record28_Field<0x8>(static_cast<const std::uint8_t*>(selector),i));
                    auto* type=static_cast<TypeMasks*>(Query_Slot2_Then_Forward(root));
                    matched=(type->Mask & bits)!=0;
                } else {
                    void* expected=static_cast<void*>(statics::Record28_Field<0x18>(static_cast<const std::uint8_t*>(selector),i));
                    matched=Query_Slot2_Then_Forward(root)==expected;
                }
                if (matched) matches|=std::uint32_t{1}<<(static_cast<unsigned>(i)&31);
                ++i;
            }
        }
    };
    auto cell=[&] { return static_cast<std::int32_t>(static_cast<std::uint32_t>(grid->Width)*static_cast<std::uint32_t>(y)+static_cast<std::uint32_t>(x)); };
    scan(grid->Cells[cell()],false);
    scan(grid->Layers[static_cast<PlayerFields*>(player)->Index].Cells[cell()],true);
    return matches;
}
REIMPL_REPLACE(0x140654d90, leaf::Match_Grid_Units_NI);

bool Evaluate_Special_Player_Targets_NI(void* self, void* context, double* result) {
    auto* evaluator=static_cast<PlayerEvaluator*>(self);
    if (!evaluator->Player) return false;
    if (!evaluator->Player->Special) {
        void* perception=static_cast<EvaluationContext*>(context)->Manager->Perception;
        // AIPerceptionSystemClass slot 8: Galactic 1404e1e00,
        // Land/Space 1406b9130, all return their target vector in RAX.
        using Targets=TargetVector* (*)(void*);
        auto* targets=(*reinterpret_cast<Targets* const*>(perception))[8](perception);
        for (std::uint32_t i=0;i<static_cast<std::uint64_t>(targets->Last-targets->First);++i) {
            auto* target=targets->First[i];
            if (!target) continue;
            auto* object=target->VTable->Get_Target_Object(target);
            if (!object) continue;
            auto ownerIndex=reinterpret_cast<UnitFields*>(object)->Owner;
            if (!collision::Find_Owner_By_Index(::players::Primary_Field<void>(),ownerIndex)) continue;
            auto* owner=static_cast<PlayerFields*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),ownerIndex));
            if (!owner->Special) continue;
            auto* linked=static_cast<PointerArray*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(object));
            for (std::int32_t j=0;j<linked->Count;++j) {
                auto* item=static_cast<UnitFields*>(linked->Items[j]);
                if (!item || !collision::Find_Owner_By_Index(::players::Primary_Field<void>(),item->Owner)) continue;
                auto* other=static_cast<PlayerFields*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),item->Owner));
                if (!other->Special) continue;
                // AITargetLocationClass slot 5: 140665670 (planet),
                // tactical 140724cd0 / 1407254a0 use the same 1404dd350 lookup.
                auto* objects=reinterpret_cast<TargetObjects*>(target->VTable->Unknown_Slot_5(target));
                if (objects) {
                    for (std::int64_t k=0;k<objects->Count;++k) {
                        auto* candidate=reinterpret_cast<UnitFields*>(objects->Objects[k]);
                        if (candidate && candidate->Owner==evaluator->Player->Id) { *result=1.0; return true; }
                    }
                }
                break;
            }
        }
    }
    *result=0.0;
    return true;
}
REIMPL_REPLACE(0x140666900, leaf::Evaluate_Special_Player_Targets_NI);

void Orient_Units_From_Entry_NI(void* self) {
    float zero[3]={0.0f,0.0f,0.0f};
    auto* mode=*engine::modes::Manager_Field<ActiveModeFields*,0x38>();
    auto* objects=static_cast<PointerArray*>(Filter_Objects_KX(mode->Objects,0x11,-1,-1,zero,0.0f,0x7fffffff,-1));
    const std::int64_t count=objects->Count;
    if (count<=0) return;
    FacingObject* object=nullptr;
    for (std::int64_t i=0;i<count;++i) {
        object=static_cast<FacingObject*>(objects->Items[i]);
        if (object && foundation::Compare_Case_Insensitive(object->Type->Name.c_str(),"ATTACKER ENTRY POSITION")==0) break;
    }
    // If no name matches, the original still uses the final non-null object.
    if (!object) return;
    Set_Attacker_Entry_MD(engine::camera::Motion_Field<void,0x0>(),object);
    float angle=object->Heading+180.0f; // .rdata 1408524f8
    while (angle>=360.0f) angle=angle-360.0f; // 1408007f4
    float radians=3.1415927410125732f*2.0f; // 1408007dc, 1408007d4
    radians=radians/360.0f;
    radians=radians*angle;
    std::uint32_t bits;
    std::memcpy(&bits,&radians,sizeof bits);
    float cosine=1.0f;
    if ((bits & 0x7f800000)>0x1d000000) cosine=foundation::Cosine(radians);
    float sine=radians;
    if ((bits & 0x7f800000)>0x1d000000) sine=foundation::Sine(radians);
    float facing[3];
    facing[0]=1.0f*cosine-0.0f*sine;
    facing[1]=1.0f*sine+0.0f*cosine;
    facing[2]=0.0f;
    auto* owner=static_cast<FacingOwner*>(self);
    for (std::int32_t i=0;i<owner->Count;++i) {
        auto* unit=owner->Units[i];
        if (!unit) continue;
        void* locomotor=unit->Get_Interface(1);
        if (!locomotor) continue;
        // LocomotorBehaviorClass slot 67: (this, float[3]); implementations
        // 1405ad3f0, 1405cb490, 14061e4b0, 140625620, 14062fe10 and
        // the 14013b7d0 false stub. Integer RAX/AL returns, ignored here.
        using Orient=std::uintptr_t (*)(void*,const float*);
        (*reinterpret_cast<Orient* const*>(locomotor))[67](locomotor,facing);
    }
}
REIMPL_REPLACE(0x140533220, leaf::Orient_Units_From_Entry_NI);
}

namespace engine::ai {
bool Galactic_Player_Callback_666900(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Special_Player_Targets_NI(p,in,const_cast<double*>(out)))!=0;}
}
