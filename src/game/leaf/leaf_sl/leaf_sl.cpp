#include "game/modes/terrain_grid.hpp"
#include "game/timing/fixed_step.hpp"
#include "game/leaf/leaf_il/leaf_api_il.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/statics/allocation.hpp"
#include "game/production/construction_record.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/collision/object_extents.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ui/component_text.hpp"
#include "game/text/font_manager.hpp"
#include "game/config/game_constants.hpp"
#include <cstdlib>
#include "game/foundation/enum_conversion.hpp"
#include "game/modes/manager.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/shader_quality.hpp"
#include "game/render/stream_drawing.hpp"
#include "game/render/mesh_render.hpp"
#include "game/render/render_features.hpp"
#include "game/render/postprocess_resources.hpp"
#include "game/render/primitive_topology.hpp"
#include "game/render/primitive_buffers.hpp"
#include "game/render/render_statistics.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/connection_manager.hpp"
#include "game/net/packet_sender.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/io/file_class.hpp"
#include "game/events/event.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_ba/leaf_api_ba.hpp"
#include <cstring>

namespace {
// Original names unknown. Typed records reflect the copies in the disassembly.
struct Record16 { std::uint32_t Words[4]; };
struct Record24 { std::uint64_t Words[3]; };
struct Record48 { Record24 First, Second; };
struct Pair8 { std::uint32_t First, Second; };
static_assert(sizeof(Record16)==16 && sizeof(Record24)==24 && sizeof(Record48)==48 && sizeof(Pair8)==8);
static_assert(offsetof(Record16,Words)==0 && offsetof(Record24,Words)==0);
static_assert(offsetof(Pair8,First)==0 && offsetof(Pair8,Second)==4);
std::uint64_t Grow_SL(std::uint64_t capacity, std::uint64_t count, std::uint64_t maximum) {
    if (capacity > maximum - capacity/2) return maximum;
    const auto grown=capacity+capacity/2;
    return grown < count ? count : grown;
}
// Evaluator's listener holds its destination at +0x28; signal has data at +0x10.
struct DestinationOwner { std::uint8_t Pad[0x28]; void* Destination; };
struct SignalData { std::uint8_t Pad[0x478]; std::uint32_t Value; };
struct Signal { void** Vtable; std::uint64_t Unknown; SignalData* Data; };
struct TypeLink { void* Type; TypeLink* Parent; };
static_assert(offsetof(DestinationOwner,Destination)==0x28);
static_assert(offsetof(SignalData,Value)==0x478);
static_assert(offsetof(Signal,Data)==0x10);
static_assert(offsetof(TypeLink,Parent)==8);
struct RandomOwner { void** Vtable; std::uint8_t Pad[0xe8]; void** Source; };
static_assert(offsetof(RandomOwner,Source)==0xf0);
}
namespace leaf {
std::uint32_t File_CRC_SL(const char* filename, std::uint32_t previous) {
    FileClass file(filename);
    if (!file.FileClass::Open(0,false)) Debug_Printf("Could not open file: %s\012",filename);
    else {
        const auto size=static_cast<std::int32_t>(file.FileClass::Size());
        if(size>0) {
            void* bytes=reimpl::call<void*>(0x140769c9c,static_cast<std::uint64_t>(size));
            file.FileClass::Read(bytes,static_cast<std::uint32_t>(size));
            previous=crc32_bytes_Entry(bytes,static_cast<std::uint32_t>(size),previous);
            file.FileClass::Close();
            reimpl::call<void>(0x140769c94,bytes,std::uint64_t{0});
            Debug_Printf("CRC: %08X - %s\012",previous,filename);
        }
    }
    return previous;
}
REIMPL_REPLACE(0x14004f060,leaf::File_CRC_SL);

std::uintptr_t Handle_Value_Signal_SL(void* self,std::uintptr_t pass_rdx,std::uintptr_t event, std::uintptr_t pass_r9) {
    if(static_cast<std::uint32_t>(event)!=0x1a) return Clear_Game_Object_Evaluator_RW(self,pass_rdx,event,pass_r9);
    auto* owner=static_cast<DestinationOwner*>(self);
    auto* signal=reinterpret_cast<Signal*>(pass_r9);
    if(!owner->Destination || !signal) return 0;
    // signature from call site 0x140731f37: rcx=signal, rdx/r8/r9 retain entry arguments.
    using Fn=const void*(*)(void*);
    const void* type=reinterpret_cast<Fn>(signal->Vtable[0])(signal);
    while(type && type!=engine::production::Object_Owner_Change_Type())std::memcpy(&type,static_cast<const std::uint8_t*>(type)+8,sizeof type);
    if(!type) return 0;
    engine::ai::Set_Root_Lookup_Id(owner->Destination,signal->Data->Value);
    return 0;
}
REIMPL_REPLACE(0x140731f00,leaf::Handle_Value_Signal_SL);

void* Insert_Record16_SL(void* self,void* position,const void* value) {
    auto* vector=static_cast<game_stl::Vector<Record16>*>(self);
    auto* at=static_cast<Record16*>(position);
    const auto size=vector->size();
    if(size==0xfffffffffffffffULL) Throw_Container_Length_RX();
    const auto capacity=Grow_SL(vector->capacity(),size+1,0xfffffffffffffffULL);
    auto* storage=static_cast<Record16*>(Allocate_Count_Records_16_IY(self,capacity));
    auto* result=storage+(at-vector->First);
    std::memcpy(result,value,16);
    if(at==vector->Last) std::memmove(storage,vector->First,size*16);
    else {
        std::memmove(storage,vector->First,static_cast<std::size_t>(at-vector->First)*16);
        std::memmove(result+1,at,static_cast<std::size_t>(vector->Last-at)*16);
    }
    if(vector->First) game_stl::Deallocate_Bytes(vector->First,vector->capacity()*16);
    *vector={storage,storage+size+1,storage+capacity};
    return result;
}
REIMPL_REPLACE(0x14010c400,leaf::Insert_Record16_SL);

void Assign_Pairs8_SL(void* self,const void* first_pointer,const void* last_pointer) {
    auto* vector=static_cast<game_stl::Vector<Pair8>*>(self);
    auto* first=static_cast<const Pair8*>(first_pointer);
    auto* last=static_cast<const Pair8*>(last_pointer);
    const auto count=static_cast<std::uint64_t>(last-first);
    auto size=vector->size();
    auto* destination=vector->First;
    if(size<count) {
        if(vector->capacity()<count) {
            if(count>0x1fffffffffffffffULL) Throw_Container_Length_RX();
            const auto capacity=Grow_SL(vector->capacity(),count,0x1fffffffffffffffULL);
            size=0;
            if(destination) { game_stl::Deallocate_Bytes(destination,vector->capacity()*8); *vector={}; }
            destination=static_cast<Pair8*>(Allocate_Count_Qwords_IY(self,capacity));
            *vector={destination,destination,destination+capacity};
        }
        const auto* middle=first+size;
        for(;first!=middle;++first,++destination) { destination->First=first->First; destination->Second=first->Second; }
        destination=vector->Last;
        for(;first!=last;++first,++destination) std::memcpy(destination,first,8);
        vector->Last=destination;
    } else {
        for(;first!=last;++first,++destination) { destination->First=first->First; destination->Second=first->Second; }
        vector->Last=vector->First+count;
    }
}
REIMPL_REPLACE(0x1405a5c60,leaf::Assign_Pairs8_SL);

void* Insert_Pointer_Vector_SL(void* self,void* position,const void* value) {
    auto* vector=static_cast<game_stl::Vector<Record24>*>(self);
    auto* at=static_cast<Record24*>(position);
    const auto size=vector->size();
    if(size==0xaaaaaaaaaaaaaaaULL) Throw_Container_Length_RX();
    const auto capacity=Grow_SL(vector->capacity(),size+1,0xaaaaaaaaaaaaaaaULL);
    auto* storage=static_cast<Record24*>(statics::Allocate<24>(self,capacity));
    auto* result=storage+(at-vector->First);
    Copy_Construct_Pointer_Vector_JL(result,value);
    using Move=void*(*)(void*,void*,void*,void*);
    if(at!=vector->Last) {
        reimpl::original<Move>(0x140438750)(vector->First,at,storage,self);
        reimpl::original<Move>(0x140438750)(at,vector->Last,result+1,self);
    } else reimpl::original<Move>(0x140438750)(vector->First,vector->Last,storage,self);
    reimpl::original<void(*)(void*,void*,std::uint64_t,std::uint64_t)>(0x14043e920)(self,storage,size+1,capacity);
    return result;
}
REIMPL_REPLACE(0x1404381d0,leaf::Insert_Pointer_Vector_SL);

void Grow_Vector_Pairs_SL(void* self,std::uint64_t count,const std::uint8_t* value) {
    auto* vector=static_cast<game_stl::Vector<Record48>*>(self);
    if(count>0x555555555555555ULL) Throw_Container_Length_RX();
    const auto size=vector->size();
    const auto capacity=Grow_SL(vector->capacity(),count,0x555555555555555ULL);
    auto* storage=static_cast<Record48*>(Allocate_Record30_Storage_KQ_Entry(reinterpret_cast<std::uintptr_t>(self),capacity));
    (void)value; // r9 is loaded from *value, but the recovered construction helper does not read it.
    void* end=Construct_Vector_Pairs_KJ(self,storage+size,count-size);
    (void)end;
    reimpl::original<void*(*)(void*,void*,void*)>(0x14019c880)(vector->First,vector->Last,storage);
    if(vector->First) {
        reimpl::original<void(*)(void*,void*,void*)>(0x14019d010)(self,vector->First,vector->Last);
        game_stl::Deallocate_Bytes(vector->First,vector->capacity()*48);
    }
    *vector={storage,storage+count,storage+capacity};
}
REIMPL_REPLACE(0x14019c6f0,leaf::Grow_Vector_Pairs_SL);

void Transform_Random_Point_SL(void* self,float* point,float* direction,std::uint8_t state) {
    auto* owner=static_cast<RandomOwner*>(self);
    float local_point[4],local_direction[4];
    Pick_Random_Records_If_Present_RV(*owner->Source,local_point,direction?local_direction:nullptr,state);
    // signature from call sites 0x14014d04b/0x14014d0f3/0x14014d181: rcx=self; rax is the matrix.
    using GetMatrix=const float*(*)(void*);
    const float* matrix=reinterpret_cast<GetMatrix>(owner->Vtable[12])(self);
    const float x=local_point[0], y=local_point[1], z=local_point[2];
    for(int row=0;row!=3;++row) point[row]=(y*matrix[row*4+1]+x*matrix[row*4])+(z*matrix[row*4+2]+matrix[row*4+3]);
    if(direction) {
        matrix=reinterpret_cast<GetMatrix>(owner->Vtable[12])(self);
        const float dx=local_direction[0],dy=local_direction[1],dz=local_direction[2];
        for(int row=0;row!=3;++row) direction[row]=(dy*matrix[row*4+1]+dx*matrix[row*4])+dz*matrix[row*4+2];
    }
}
REIMPL_REPLACE(0x14014d010,leaf::Transform_Random_Point_SL);
} // namespace leaf

#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_qd/leaf_api_qd.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
namespace {
// 10-byte packed default record; byte 5 is deliberately untouched by construction.
struct Record10 { std::uint8_t Zero[3], Invalid3, Invalid4, Unknown5; std::uint16_t Word6,Word8; };
static_assert(sizeof(Record10)==10);
static_assert(offsetof(Record10,Zero)==0 && offsetof(Record10,Invalid3)==3 && offsetof(Record10,Invalid4)==4);
static_assert(offsetof(Record10,Word6)==6 && offsetof(Record10,Word8)==8);
// 40-byte record from 673490: three coordinates, a handle, index, value and mask.
struct MaskRecord40 { std::uint32_t Coordinates[3],UnknownC; std::uint64_t Handle; std::uint32_t Index,Value,Flags,Mask; };
static_assert(sizeof(MaskRecord40)==40);
static_assert(offsetof(MaskRecord40,Coordinates)==0 && offsetof(MaskRecord40,Handle)==0x10);
static_assert(offsetof(MaskRecord40,Index)==0x18 && offsetof(MaskRecord40,Value)==0x1c && offsetof(MaskRecord40,Flags)==0x20 && offsetof(MaskRecord40,Mask)==0x24);
struct Record28 { std::uint16_t First,Second; std::uint32_t Words[6]; };
static_assert(sizeof(Record28)==28);
static_assert(offsetof(Record28,First)==0 && offsetof(Record28,Second)==2 && offsetof(Record28,Words)==4);
struct TextureRecord144 { std::uint8_t Data[0x90]; };
static_assert(sizeof(TextureRecord144)==0x90);
struct TextRecord208 { std::uint8_t Data[0xd0]; };
static_assert(sizeof(TextRecord208)==0xd0);
struct KeyedText40 { std::uint32_t Key,Unknown4; game_stl::String Text; };
static_assert(sizeof(KeyedText40)==40 && offsetof(KeyedText40,Key)==0 && offsetof(KeyedText40,Text)==8);
std::uint64_t Checked_Grow_SL(std::uint64_t capacity,std::uint64_t count,std::uint64_t maximum) {
    if(capacity>maximum-capacity/2) leaf::Throw_Bad_Array_New_Length_Entry();
    const auto result=capacity+capacity/2<count?count:capacity+capacity/2;
    if(result>maximum) leaf::Throw_Bad_Array_New_Length_Entry();
    return result;
}
void Copy_Record28_SL(Record28* destination,const Record28* source) {
    destination->First=source->First; destination->Second=source->Second;
    for(int i=0;i!=6;++i) destination->Words[i]=source->Words[i];
}
}
namespace leaf {
void Grow_Records10_SL(void* self,std::uint64_t count) {
    auto* vector=static_cast<game_stl::Vector<Record10>*>(self);
    if(count>0x1999999999999999ULL) Throw_Container_Length_RX();
    const auto size=vector->size(),capacity=Grow_SL(vector->capacity(),count,0x1999999999999999ULL);
    auto* storage=static_cast<Record10*>(Allocate_Records10_LL(self,capacity));
    for(auto* p=storage+size;p!=storage+count;++p) {
        p->Zero[2]=p->Zero[1]=p->Zero[0]=0; p->Invalid4=0xff; p->Invalid4=0xff; p->Invalid3=0xff; p->Word8=0; p->Word6=0;
    }
    auto* out=storage;
    for(auto* p=vector->First;p!=vector->Last;++p,++out) { std::memcpy(out,p,8); out->Word8=p->Word8; }
    if(vector->First) game_stl::Deallocate_Bytes(vector->First,vector->capacity()*10);
    *vector={storage,storage+count,storage+capacity};
}
REIMPL_REPLACE(0x1401a4740,leaf::Grow_Records10_SL);

void Grow_Mask_Records40_SL(void* self,std::uint64_t count) {
    auto* vector=static_cast<game_stl::Vector<MaskRecord40>*>(self);
    if(count>0x666666666666666ULL) Throw_Container_Length_RX();
    const auto size=vector->size(),capacity=Checked_Grow_SL(vector->capacity(),count,0x666666666666666ULL);
    auto* storage=static_cast<MaskRecord40*>(game_stl::Allocate_Bytes(capacity*40));
    for(auto* p=storage+size;p!=storage+count;++p) {
        p->Coordinates[0]=p->Coordinates[1]=p->Coordinates[2]=0; p->Handle=0; p->Index=0xffffffff; p->Value=0; p->Flags=0; p->Mask=0x3fffff;
    }
    auto* out=storage;
    for(auto* p=vector->First;p!=vector->Last;++p,++out) {
        for(int i=0;i!=3;++i) out->Coordinates[i]=p->Coordinates[i];
        out->Handle=p->Handle; out->Index=p->Index; out->Value=p->Value; out->Flags=p->Flags; out->Mask=p->Mask;
    }
    if(vector->First) game_stl::Deallocate_Bytes(vector->First,vector->capacity()*40);
    *vector={storage,storage+count,storage+capacity};
}
REIMPL_REPLACE(0x140673490,leaf::Grow_Mask_Records40_SL);

void* Insert_Dword_SL(void* self,void* position,const std::uint32_t* value) {
    auto* vector=static_cast<game_stl::Vector<std::uint32_t>*>(self);
    auto* at=static_cast<std::uint32_t*>(position);
    const auto size=vector->size();
    if(size==0x3fffffffffffffffULL) Throw_Container_Length_RX();
    const auto capacity=Checked_Grow_SL(vector->capacity(),size+1,0x3fffffffffffffffULL);
    auto* storage=static_cast<std::uint32_t*>(game_stl::Allocate_Bytes(capacity*4));
    auto* result=storage+(at-vector->First); *result=*value;
    auto* out=storage;
    for(auto* p=vector->First;p!=at;++p,++out) *out=*p;
    if(at!=vector->Last) { out=result+1; for(auto* p=at;p!=vector->Last;++p,++out) *out=*p; }
    if(vector->First) game_stl::Deallocate_Bytes(vector->First,vector->capacity()*4);
    *vector={storage,storage+size+1,storage+capacity};
    return result;
}
REIMPL_REPLACE(0x1402d1630,leaf::Insert_Dword_SL);

std::uintptr_t Assign_Records28_SL(void* self,const void* first_pointer,const void* last_pointer) {
    auto* vector=static_cast<game_stl::Vector<Record28>*>(self);
    auto* first=static_cast<const Record28*>(first_pointer);
    auto* last=static_cast<const Record28*>(last_pointer);
    const auto count=static_cast<std::uint64_t>(last-first);
    auto size=vector->size();
    std::uintptr_t result=static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(vector->Last)-reinterpret_cast<std::uintptr_t>(vector->First))*0x4924924924924925ULL;
    if(size<count) {
        if(vector->capacity()<count) {
            if(count>0x924924924924924ULL) Throw_Container_Length_RX();
            const auto capacity=Grow_SL(vector->capacity(),count,0x924924924924924ULL);
            size=0;
            if(vector->First) { game_stl::Deallocate_Bytes(vector->First,vector->capacity()*28); *vector={}; }
            auto* storage=static_cast<Record28*>(statics::Allocate<28>(self,capacity));
            *vector={storage,storage,storage+capacity};
            result=reinterpret_cast<std::uintptr_t>(vector->End);
        }
        auto* out=vector->First;
        const auto* middle=first+size;
        for(;first!=middle;++first,++out) { Copy_Record28_SL(out,first); result=reinterpret_cast<std::uintptr_t>(first+1); }
        out=vector->Last;
        for(;first!=last;++first,++out) { Copy_Record28_SL(out,first); result=reinterpret_cast<std::uintptr_t>(first+1); }
        vector->Last=out;
    } else {
        auto* out=vector->First;
        for(;first!=last;++first,++out) { Copy_Record28_SL(out,first); result=reinterpret_cast<std::uintptr_t>(first+1); }
        vector->Last=vector->First+count;
    }
    return result;
}
REIMPL_REPLACE(0x14016b9b0,leaf::Assign_Records28_SL);

void* Grow_TextureRects_SL(void* self,std::uint64_t count) {
    auto* vector=static_cast<game_stl::Vector<TextureRecord144>*>(self);
    if(count>0x1c71c71c71c71c7ULL) Throw_Container_Length_RX();
    const auto size=vector->size(),capacity=Grow_SL(vector->capacity(),count,0x1c71c71c71c71c7ULL);
    auto* storage=static_cast<TextureRecord144*>(Allocate_Records144_LL(self,capacity));
    for(auto* p=storage+size;p!=storage+count;++p) Construct_TextureRectClass(p);
    auto* out=storage;
    for(auto* p=vector->First;p!=vector->Last;++p,++out) TextureRectClass_Copy_NT(out,p);
    // The two slot-0 cleanup loops at 1401ca4fe and 1401ca578 are empty on normal completion.
    return TextureRect_Reset_Storage_NF(self,storage,count,capacity);
}
REIMPL_REPLACE(0x1401ca3e0,leaf::Grow_TextureRects_SL);

void* Insert_Locomotor_Element_SL(void* self,void* position,const void* value) {
    auto* vector=static_cast<game_stl::Vector<LocomotorElement>*>(self);
    auto* at=static_cast<LocomotorElement*>(position);
    const auto size=vector->size();
    if(size==0x249249249249249ULL) Throw_Container_Length_RX();
    const auto capacity=Grow_SL(vector->capacity(),size+1,0x249249249249249ULL);
    auto* storage=static_cast<LocomotorElement*>(statics::Allocate<112>(self,capacity));
    auto* result=storage+(at-vector->First);
    new(result) LocomotorElement(*static_cast<const LocomotorElement*>(value));
    auto* out=storage;
    for(auto* p=vector->First;p!=at;++p,++out) new(out) LocomotorElement(*p);
    if(at!=vector->Last) { out=result+1; for(auto* p=at;p!=vector->Last;++p,++out) new(out) LocomotorElement(*p); }
    Replace_Locomotor_Buffer_IL(vector,storage,size+1,capacity);
    return result;
}
REIMPL_REPLACE(0x1405538c0,leaf::Insert_Locomotor_Element_SL);




void Grow_Keyed_Text_SL(void* self,std::uint64_t count) {
    auto* vector=static_cast<game_stl::Vector<KeyedText40>*>(self);
    if(count>0x666666666666666ULL) Throw_Container_Length_RX();
    const auto size=vector->size(),capacity=Checked_Grow_SL(vector->capacity(),count,0x666666666666666ULL);
    auto* storage=static_cast<KeyedText40*>(game_stl::Allocate_Bytes(capacity*40));
    for(auto* p=storage+size;p!=storage+count;++p) {
        p->Key=0; p->Text.Pointer=nullptr; p->Text.Size=0; p->Text.Capacity=0; p->Text.Capacity=15; p->Text.Buffer[0]=0;
    }
    Destroy_Keyed_Text_Range_LT(storage+count,storage+count);
    Move_Keyed_Text_Range_QD(self,vector->First,vector->Last,storage);
    if(vector->First) {
        Destroy_Keyed_Text_Range_LT(vector->First,vector->Last);
        game_stl::Deallocate_Bytes(vector->First,vector->capacity()*40);
    }
    *vector={storage,storage+count,storage+capacity};
}
REIMPL_REPLACE(0x14024c7a0,leaf::Grow_Keyed_Text_SL);
} // namespace leaf

#include <windows.h>
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_oc/leaf_api_oc.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
namespace {
struct WordRecord8 { std::int32_t Value; std::uint16_t Flag,Zero; };
static_assert(sizeof(WordRecord8)==8);
struct WordVector { void* Vtable; WordRecord8* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(WordVector,Data)==8 && offsetof(WordVector,Count)==0x10 && offsetof(WordVector,Capacity)==0x14);
struct BitIterator { std::uint32_t* Word; std::uint64_t Bit; };
struct BitVector { std::uint32_t* First; std::uint32_t* Last; std::uint32_t* End; std::uint64_t Size; };
static_assert(offsetof(BitIterator,Word)==0 && offsetof(BitIterator,Bit)==8);
static_assert(offsetof(BitVector,First)==0 && offsetof(BitVector,Last)==8 && offsetof(BitVector,Size)==0x18);
std::int64_t Bit_Position_SL(const BitVector* vector,const BitIterator& iterator) {
    return static_cast<std::int64_t>((reinterpret_cast<std::uintptr_t>(iterator.Word)-reinterpret_cast<std::uintptr_t>(vector->First))>>2)*32+static_cast<std::int64_t>(iterator.Bit);
}
BitIterator Bit_At_SL(std::uint32_t* base,std::int64_t position) { return {base+(position>>5),static_cast<std::uint64_t>(position)&31}; }
struct TextMeasureOwner {
    std::uint8_t Pad0[0x608]; game_stl::WString Text;
    std::uint8_t Pad628[0x40]; std::uint8_t Measure[0x40]; float Scale;
    std::uint8_t Pad6ac[0xfc]; void* Font;
    std::uint8_t Pad7b0[0x18]; std::int32_t Characters; float Width;
};
static_assert(offsetof(TextMeasureOwner,Text)==0x608 && offsetof(TextMeasureOwner,Measure)==0x668);
static_assert(offsetof(TextMeasureOwner,Scale)==0x6a8 && offsetof(TextMeasureOwner,Font)==0x7a8);
static_assert(offsetof(TextMeasureOwner,Characters)==0x7c8 && offsetof(TextMeasureOwner,Width)==0x7cc);
struct BudgetOwner { game_stl::String Name; std::uint8_t Pad20[0x98]; std::uint8_t Allowances[0x10]; };
struct BudgetNode { std::uint8_t Pad[0x14]; float Value; };
static_assert(offsetof(BudgetOwner,Name)==0 && offsetof(BudgetOwner,Allowances)==0xb8 && offsetof(BudgetNode,Value)==0x14);
struct RenderVertexOwner { std::uint32_t Format,Unknown4; void*** Buffers; };
struct RenderIndexOwner { void*** Buffers; };
struct RenderStats { std::uint8_t Pad[0x14]; float Draws; std::uint8_t Tail[0x18]; };
static_assert(sizeof(RenderStats)==0x30 && offsetof(RenderStats,Draws)==0x14);
static_assert(offsetof(RenderVertexOwner,Format)==0 && offsetof(RenderVertexOwner,Buffers)==8);
}
namespace leaf {
void Resize_Word_Vector_SL(void* self,std::uint32_t count,std::uint8_t activate,std::uint8_t preserve) {
    auto* vector=static_cast<WordVector*>(self);
    if(!count) foundation::free_dynamic_vector_storage(self);
    else {
        const auto signed_count=static_cast<std::int32_t>(count);
        const auto bytes=static_cast<std::uint64_t>(static_cast<std::int64_t>(signed_count))*8;
        WordRecord8* storage;
        if(static_cast<std::int32_t>(vector->Capacity)<0) {
            using GetHeap=HANDLE(WINAPI*)();
            HANDLE heap=(*reimpl::at<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap))();
            if(vector->Data) {
                using Reallocate=LPVOID(WINAPI*)(HANDLE,DWORD,LPVOID,SIZE_T);
                storage=static_cast<WordRecord8*>((*reimpl::at<Reallocate>(reimpl::Import::KERNEL32_HeapReAlloc))(heap,0,vector->Data,bytes));
            } else {
                using Allocate=LPVOID(WINAPI*)(HANDLE,DWORD,SIZE_T);
                storage=static_cast<WordRecord8*>((*reimpl::at<Allocate>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,bytes));
            }
        } else {
            const auto allocation=static_cast<std::uint64_t>(static_cast<std::int64_t>(signed_count))>UINT64_MAX/8?UINT64_MAX:bytes;
            storage=static_cast<WordRecord8*>(reimpl::call<void*>(0x140769c9c,allocation));
            if(storage) for(std::int64_t i=0;i!=signed_count;++i)
                reimpl::original<WordRecord8*(*)(WordRecord8*,std::int32_t,std::uint16_t)>(0x140202370)(storage+i,0,0);
            if(vector->Data) {
                if(preserve) {
                    const auto old_capacity=static_cast<std::int32_t>(vector->Capacity<<1)>>1;
                    const auto copies=signed_count<old_capacity?signed_count:old_capacity;
                    for(std::int32_t i=0;i<copies;++i) Copy_Word_RW(storage+i,vector->Data+i);
                }
                reimpl::call<void>(0x140769c94,vector->Data,std::uint64_t{0});
            }
        }
        const bool empty=vector->Data==nullptr;
        vector->Data=storage;
        vector->Capacity=(vector->Capacity&0x80000000)|(count&0x7fffffff);
        if(empty) vector->Count=0;
        else if(vector->Count>signed_count) vector->Count=signed_count;
    }
    if(activate) vector->Count=static_cast<std::int32_t>(vector->Capacity<<1)>>1;
}
REIMPL_REPLACE(0x140339350,leaf::Resize_Word_Vector_SL);

void* Erase_Bit_Range_SL(void* self,void* output,const void* first,const void* last) {
    auto* vector=static_cast<BitVector*>(self);
    const BitIterator begin=vector->Size?Bit_At_SL(vector->First,Bit_Position_SL(vector,*static_cast<const BitIterator*>(first))):BitIterator{vector->First,0};
    BitIterator end=vector->Size?Bit_At_SL(vector->First,Bit_Position_SL(vector,*static_cast<const BitIterator*>(last))):BitIterator{vector->First,0};
    const auto position=Bit_Position_SL(vector,begin);
    if(begin.Word!=end.Word || begin.Bit!=end.Bit) {
        auto destination=begin;
        const auto limit=Bit_At_SL(vector->First,static_cast<std::int64_t>(vector->Size));
        while(end.Word!=limit.Word || end.Bit!=limit.Bit) {
            const auto mask=std::uint32_t{1}<<destination.Bit;
            if((*end.Word&(std::uint32_t{1}<<end.Bit))!=0) *destination.Word|=mask;
            else *destination.Word&=~mask;
            if(destination.Bit<31) ++destination.Bit; else { destination.Bit=0; ++destination.Word; }
            if(end.Bit<31) ++end.Bit; else { end.Bit=0; ++end.Word; }
        }
        const auto count=static_cast<std::uint64_t>(Bit_Position_SL(vector,destination));
        if(count>INT64_MAX) { Throw_Length_Error_SC(); __debugbreak(); }
        const auto words=(count+31)>>5;
        if(words<static_cast<std::uint64_t>(vector->Last-vector->First)) {
            std::memmove(vector->First+words,vector->Last,0);
            vector->Last=vector->First+words;
        }
        vector->Size=count;
        if(count&31) vector->First[words-1]&=(std::uint32_t{1}<<(count&31))-1;
    }
    *static_cast<BitIterator*>(output)=Bit_At_SL(vector->First,position);
    return output;
}
REIMPL_REPLACE(0x14067ddc0,leaf::Erase_Bit_Range_SL);

void Measure_Text_Prefix_SL(void* self) {
    auto* owner=static_cast<TextMeasureOwner*>(self);
    const auto length=static_cast<std::int32_t>(owner->Text.Size);
    if(length==0 || owner->Characters<0) { owner->Characters=0; owner->Width=0; return; }
    owner->Width=0;
    if(owner->Characters>length) owner->Characters=length;
    if(owner->Characters==length) {
        owner->Width=leaf::Count_Times_Scale_Fraction(engine::ui::Command_Bar_At<void,0x140b27f60>(),owner->Measure);
        return;
    }
    if(owner->Characters==0) return;
    auto count=static_cast<std::uint64_t>(owner->Characters);
    if(count>owner->Text.Size) count=owner->Text.Size;
    game_stl::WString text; text.Pointer=nullptr; text.Size=0; text.Capacity=7;
    const auto* source=owner->Text.c_str();
    if(count<8) { text.Size=count; std::memmove(text.Buffer,source,count*2); text.Buffer[count]=0; }
    else {
        if(count>0x7ffffffffffffffeULL) Throw_Vector_Too_Long_RW();
        const auto rounded=count|7;
        const auto capacity=rounded>0x7ffffffffffffffeULL?0x7ffffffffffffffeULL:(rounded<10?10:rounded);
        auto* storage=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&text,capacity+1));
        text.Size=count; text.Capacity=capacity;
        std::memmove(storage,source,count*2); storage[count]=0; text.Pointer=storage;
    }
    void* font=owner->Font?owner->Font:engine::text::Component_Fallback_Font();
    const float scale=owner->Scale;
    const float width=leaf_f::Measure_Text_Width_Ratio(reinterpret_cast<const std::wstring*>(&text),font,0);
    owner->Width=static_cast<float>(Read_First_Of_Zeroed_Pair())**engine::ui::Command_Bar_At<float,0x140b28f60>()*scale*width;
    game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x1403509e0,leaf::Measure_Text_Prefix_SL);

bool Read_Budget_Allowances_SL(void* self,void* cursor) {
    auto* owner=static_cast<BudgetOwner*>(self);
    if(static_cast<std::int32_t>(Xml_Cursor_Enter_First_Child_KS_Entry(cursor))<0) return true;
    std::int32_t status;
    do {
        std::string category;
        if(static_cast<std::int32_t>(Xml_Cursor_Get_Name(cursor,&category))<0) {
            Debug_Printf("Unknown error reading category name for budget allowance in AI template %s.\012",owner->Name.c_str());  return false;
        }
        std::uint64_t key;
        void* categories=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Goal_Category));
        // signature from call site 140672d96: rcx=registry, rdx=string, r8=8-byte output; al tested.
        using Lookup=bool(*)(void*,const game_stl::String*,std::uint64_t*);
        if(!(*static_cast<Lookup**>(categories))[4](categories,reinterpret_cast<const game_stl::String*>(&category),&key)) {
            Debug_Printf("Unrecognised category %s for budget allowance in AI template %s.\012",category.c_str(),owner->Name.c_str());  return false;
        }
        std::string value;
        if(static_cast<std::int32_t>(Xml_Cursor_Get_Text(cursor,&value))<0) {
            Debug_Printf("Unknown error reading value for budget allowance in AI template %s.\012",owner->Name.c_str());   return false;
        }
        void* node_slot[2];
        auto** found=static_cast<BudgetNode**>(Insert_Damage_Count_QQ(owner->Allowances,node_slot,reinterpret_cast<const std::uint32_t*>(&key)));
        auto* node=*found;
        const double parsed=std::atof(value.c_str());
        node->Value=static_cast<float>(parsed);
        status=static_cast<std::int32_t>(Xml_Cursor_Next_Sibling(cursor));
         
    } while(status>=0);
    return static_cast<std::int32_t>(Xml_Cursor_Exit_To_Parent_KS_Entry(cursor))>=0;
}
REIMPL_REPLACE(0x140672d20,leaf::Read_Budget_Allowances_SL);

std::uintptr_t Draw_Buffer_Primitives_SL(std::int32_t vertex_buffer,std::uint32_t first,std::int32_t index_buffer,std::uint32_t start_index,std::uint32_t vertices,std::uint32_t primitives,std::int32_t type,std::uint32_t effect,std::int32_t alternate,std::int32_t cull) {
    const int quality=effect==8&&engine::graphics::Render_Features().Stencil?engine::graphics::Shader_Quality():0;
    return engine::graphics::Draw_Pooled_Primitive_Range(vertex_buffer,first,index_buffer,start_index,vertices,primitives,type,effect,alternate,cull,quality);
}
REIMPL_REPLACE(0x1401805b0,leaf::Draw_Buffer_Primitives_SL);
} // namespace leaf

#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/gameobject/go_d/go_d.hpp"
namespace {
struct EventNode { void** Vtable; std::uint64_t Unknown8; EventNode* Next; EventNode* Previous; std::uint32_t Kind; };
struct EventQueue { void** Vtable; EventNode* First; EventNode* Last; std::int32_t Count; };
static_assert(offsetof(EventNode,Next)==0x10 && offsetof(EventNode,Previous)==0x18 && offsetof(EventNode,Kind)==0x20);
static_assert(offsetof(EventQueue,First)==8 && offsetof(EventQueue,Last)==0x10 && offsetof(EventQueue,Count)==0x18);
struct TreeNode { TreeNode* Left; TreeNode* Parent; TreeNode* Right; std::uint8_t Colour,Nil; std::uint8_t Pad1a[6]; std::uintptr_t Key; void** Value; };
static_assert(offsetof(TreeNode,Left)==0 && offsetof(TreeNode,Parent)==8 && offsetof(TreeNode,Right)==0x10 && offsetof(TreeNode,Nil)==0x19 && offsetof(TreeNode,Key)==0x20 && offsetof(TreeNode,Value)==0x28);
struct KeyTreeOwner { void** Vtable; std::uint64_t Unknown8; TreeNode* Head; std::uint64_t Size; std::uintptr_t Current; };
static_assert(offsetof(KeyTreeOwner,Head)==0x10 && offsetof(KeyTreeOwner,Size)==0x18 && offsetof(KeyTreeOwner,Current)==0x20);
struct TreeLocation { TreeNode* Parent; std::uint32_t Left; std::uint32_t Pad; };
static_assert(sizeof(TreeLocation)==16);
struct SelectionItem { std::uint8_t Pad[0x58]; std::int32_t Player; };
struct SelectionVisual { void** Vtable; std::uint8_t Pad8[0x28]; float X,Y; };
struct SelectionBounds { std::uint8_t Pad0[0x14]; float Width,Height; std::uint8_t Pad1c[0x14]; float Scale; };
struct SelectionOwner { std::uint8_t Pad0[0xfc0]; void* Camera; std::uint8_t Padfc8[0x1030]; TreeNode* Head; std::uint8_t Pad2000[0x11c]; std::int32_t Mode; std::uint8_t Pad2120[0x57b]; std::uint8_t Style; };
static_assert(offsetof(SelectionOwner,Camera)==0xfc0 && offsetof(SelectionOwner,Head)==0x1ff8 && offsetof(SelectionOwner,Mode)==0x211c && offsetof(SelectionOwner,Style)==0x269b);
static_assert(offsetof(SelectionItem,Player)==0x58 && offsetof(SelectionVisual,X)==0x30 && offsetof(SelectionVisual,Y)==0x34);
static_assert(offsetof(SelectionBounds,Width)==0x14 && offsetof(SelectionBounds,Height)==0x18 && offsetof(SelectionBounds,Scale)==0x30);
struct PointerDynamic { void* Vtable; void** Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(PointerDynamic,Data)==8 && offsetof(PointerDynamic,Count)==0x10 && offsetof(PointerDynamic,Capacity)==0x14);
TreeNode* Next_Node_SL(TreeNode* node) {
    if(!node->Right->Nil) { node=node->Right; while(!node->Left->Nil) node=node->Left; }
    else { auto* parent=node->Parent; while(!parent->Nil && node==parent->Right) { node=parent; parent=parent->Parent; } node=parent; }
    return node;
}
}
namespace leaf {
bool Add_Outgoing_Event_SL(void* self,void* value) {
    if(!value)return false;
    const bool suppress=!*engine::modes::Manager_Field<std::uint8_t,0xb0>() && leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>());
    return events::Publish_Outgoing(self,value,suppress,[]()->std::int32_t{return static_cast<std::int32_t>(Current_Pointer_Field_4C(::players::Primary_Field<void>()));});
}
REIMPL_REPLACE(0x1403b01f0,leaf::Add_Outgoing_Event_SL);



void Collect_Selection_Rect_SL(void* self,void* output,const float* first,const float* last) {
    auto* owner=static_cast<SelectionOwner*>(self); auto* result=static_cast<PointerDynamic*>(output);
    if(owner->Mode!=2 || owner->Style==2) return;
    float ray[4],upper[4],lower[4],point[4];
    Camera_Pixel_Ray_RY(owner->Camera,static_cast<std::int32_t>(first[0]),static_cast<std::int32_t>(first[1]),upper,ray);
    Camera_Pixel_Ray_RY(owner->Camera,static_cast<std::int32_t>(last[0]),static_cast<std::int32_t>(last[1]),lower,ray);
    for(auto* node=owner->Head->Left;node!=owner->Head;node=Next_Node_SL(node)) {
        void* item=reinterpret_cast<void*>(node->Key);
        if(static_cast<SelectionItem*>(item)->Player!=Current_Pointer_Field_4C(::players::Primary_Field<void>())) continue;
        auto* visual=static_cast<SelectionVisual*>(*node->Value);
        Camera_Pixel_Ray_RY(owner->Camera,static_cast<std::int32_t>(visual->X),static_cast<std::int32_t>(visual->Y),point,ray);
        visual=static_cast<SelectionVisual*>(*node->Value);
        // signatures from call sites 1402f68f6/1402f68fe: only rcx defined after the ray call; rax is bounds pointer.
        auto* bounds=reinterpret_cast<SelectionBounds*(*)(void*)>(visual->Vtable[owner->Style==0?0x268/8:0x260/8])(visual);
        const auto inside=[&](float x,float y) { return !(upper[0]>x || x>lower[0] || lower[1]>y || y>upper[1]); };
        bool selected=inside(point[0],point[1]);
        if(!selected) {
            const float height=bounds->Scale*bounds->Height,width=bounds->Scale*bounds->Width;
            float x=point[0]-width/2.0f,y=height/2.0f+point[1];
            selected=inside(x,y); if(!selected) { x=x+width; selected=inside(x,y); }
            if(!selected) { y=y-height; selected=inside(x,y); }
            if(!selected) { x=x-width; selected=inside(x,y); }
        }
        if(selected && gameobject::Is_Selection_Flag_Set(static_cast<GameObjectClass*>(item))) {
            auto count=result->Count;
            const auto capacity=static_cast<std::int32_t>(result->Capacity<<1)>>1;
            if(count>=capacity) {
                const auto growth=capacity/10<10?10:capacity/10;
                Resize_Pointer_Vector_BV(output,static_cast<std::uint32_t>(capacity+growth),0,1); count=result->Count;
            }
            result->Data[count]=item; ++result->Count;
        }
    }
}
REIMPL_REPLACE(0x1402f67c0,leaf::Collect_Selection_Rect_SL);
} // namespace leaf

namespace {
struct FrameRecord { std::uint32_t Checksum,Unknown4; std::int32_t Commands; };
struct PeerFrames { FrameRecord Records[256]; std::uint32_t LastFrame; };
static_assert(sizeof(FrameRecord)==12 && offsetof(FrameRecord,Checksum)==0 && offsetof(FrameRecord,Commands)==8);
static_assert(offsetof(PeerFrames,LastFrame)==0xc00);
struct SyncPlayer { std::uint8_t Pad0[0x28]; game_stl::WString Name; std::uint8_t Pad48[4]; std::int32_t Id; std::uint8_t Pad50[0x12]; std::uint8_t Active; std::uint8_t Pad63[0x11d]; std::uint8_t Connected; };
static_assert(offsetof(SyncPlayer,Name)==0x28 && offsetof(SyncPlayer,Id)==0x4c && offsetof(SyncPlayer,Active)==0x62 && offsetof(SyncPlayer,Connected)==0x180);
struct FrameSync {
    std::uint32_t Frame,Unknown4,MaxAhead; std::uint8_t Padc[0xc]; std::uint32_t Rate;
    std::uint8_t Pad1c[0x18]; std::uint8_t Disabled,Unknown35,Unknown36,Slow;
    std::uint8_t Pad38[0x18]; std::uint32_t LastTime; FrameRecord Checksums[256];
    std::uint8_t Padc54[0x14]; PeerFrames** Peers; std::uint8_t Padc70[0x14]; std::int32_t WaitingPlayer;
    std::uint8_t Padc88[0xa428]; std::uint8_t Paused,Step,WaitForCommands,Waiting,Unknownb4,Fast;
};
static_assert(offsetof(FrameSync,Frame)==0 && offsetof(FrameSync,MaxAhead)==8 && offsetof(FrameSync,Rate)==0x18);
static_assert(offsetof(FrameSync,Disabled)==0x34 && offsetof(FrameSync,Slow)==0x37 && offsetof(FrameSync,LastTime)==0x50 && offsetof(FrameSync,Checksums)==0x54);
static_assert(offsetof(FrameSync,Peers)==0xc68 && offsetof(FrameSync,WaitingPlayer)==0xc84);
static_assert(offsetof(FrameSync,Paused)==0xb0b0 && offsetof(FrameSync,Step)==0xb0b1 && offsetof(FrameSync,WaitForCommands)==0xb0b2 && offsetof(FrameSync,Waiting)==0xb0b3 && offsetof(FrameSync,Fast)==0xb0b5);
std::int32_t Player_Count_SL() {
    return static_cast<std::int32_t>(static_cast<std::int64_t>(*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3);
}
SyncPlayer* Player_At_SL(std::int32_t index) { return reimpl::original<SyncPlayer*(*)(void*,std::int32_t)>(0x140294be0)(::players::Primary_Field<void>(),index); }
// Income breakdown is an MSVC list of 64-byte nodes containing a RecordKey.
struct IncomeNode { IncomeNode* Next; IncomeNode* Previous; float Value; std::int32_t Expiry; std::uint32_t Text; std::uint32_t Pad1c; leaf_h::RecordKey Key; };
struct IncomeList { IncomeNode* Head; std::uint64_t Size; };
static_assert(sizeof(IncomeNode)==0x40 && offsetof(IncomeNode,Value)==0x10 && offsetof(IncomeNode,Expiry)==0x14 && offsetof(IncomeNode,Text)==0x18 && offsetof(IncomeNode,Key)==0x20);
struct IncomePlayer { std::uint8_t Pad[0x68]; void* Faction; };
struct IncomeOwnerData { std::uint8_t Pad[0x6c]; std::int32_t Player; };
struct IncomeObject { std::uint8_t Pad0[0xb8]; IncomeOwnerData* Owner; std::uint8_t Padc0[0x1d8]; void* Type; };
static_assert(offsetof(IncomePlayer,Faction)==0x68 && offsetof(IncomeOwnerData,Player)==0x6c);
static_assert(offsetof(IncomeObject,Owner)==0xb8 && offsetof(IncomeObject,Type)==0x298);
}
namespace leaf {
bool Schedule_Frame_SL(void* self,std::uint32_t now,std::int32_t* delay,std::uint8_t* command_wait,
                       const engine::timing::Fixed_Step* clock) {
    auto* sync=static_cast<FrameSync*>(self);
    *delay=0; *command_wait=0; sync->WaitingPlayer=-1;
    if(sync->Disabled) return false;
    const auto mode=*engine::modes::Manager_Field<std::int32_t,0x18>();
    if(mode==0 || mode==3) {
        if(clock && clock->Rate()) {
            *delay=static_cast<std::int32_t>(clock->Delay());
            if(*delay) return false;
        } else if(sync->Rate) {
            std::uint32_t rate=sync->Rate;
            if(sync->Fast) rate=120;
            if(sync->Slow) rate=30;
            const auto interval=static_cast<std::uint32_t>(1000/static_cast<std::int32_t>(rate));
            if(now-sync->LastTime<interval) { *delay=static_cast<std::int32_t>((sync->LastTime-now)+interval); return false; }
        }
        if(sync->Paused && !sync->Step) return false;
        sync->Step=0;
        if(sync->WaitForCommands) {
            if(sync->Waiting && reimpl::original<bool(*)(void*,std::int32_t)>(0x1402c1250)(events::Scheduled_Field<void,0x0>(),static_cast<std::int32_t>(sync->Frame+1))) { *command_wait=1; return false; }
            if(sync->WaitForCommands) sync->Waiting=1;
        }
        sync->LastTime=now; return true;
    }
    if(mode!=1 && mode!=2 && mode!=4) return false;
    if(Count_Flagged62_And_180(::players::Primary_Field<void>())<=1) return true;
    std::uint32_t minimum=0xffffffff; std::int32_t minimum_index=-1; SyncPlayer* slowest=nullptr; bool all_behind=true;
    if(Player_Count_SL()<1) return false;
    for(std::int32_t i=0;i<Player_Count_SL();++i) {
        if(i==*::players::Primary_Field<std::int32_t, 0x30>()) continue;
        auto* player=Player_At_SL(i);
        if(!player || !player->Active || !player->Connected) continue;
        const auto id=player->Id;
        if(!net::Manager_By_Id<void>(net::Primary_Connections(),id)) continue;
        auto* frames=sync->Peers[id]; if(!frames) continue;
        const auto frame=frames->LastFrame;
        if(frame==0xffffffff) return false;
        if(frame<minimum) { minimum=frame; minimum_index=i; slowest=player; }
        else if(frame>=sync->Frame) all_behind=false;
    }
    if(minimum==0xffffffff) return false;
    if(minimum_index!=-1 && minimum<sync->Frame && sync->MaxAhead<=sync->Frame-minimum) {
        sync->WaitingPlayer=slowest->Id;
        if(net::Packet_Trace_Flag()) Debug_Printf("FrameSynchronizer waiting for player %ls. My frame = %d, their frame = %d, MaxAhead = %d\012",slowest->Name.c_str(),sync->Frame,minimum,sync->MaxAhead);
        return false;
    }
    if(sync->Rate) {
        const auto rate=sync->Rate+(all_behind?5u:10u);
        const auto interval=static_cast<std::uint32_t>(1000/static_cast<std::int32_t>(rate));
        if(now-sync->LastTime<interval) return false;
    }
    const auto index=(sync->Frame-sync->MaxAhead+1)&255;
    for(std::int32_t i=0;i<Player_Count_SL();++i) {
        if(i==*::players::Primary_Field<std::int32_t, 0x30>()) continue;
        auto* player=Player_At_SL(i);
        if(!player || !player->Active || !player->Connected) continue;
        auto* frames=sync->Peers[player->Id]; if(!frames) continue;
        const auto& record=frames->Records[index]; const auto own=sync->Checksums[index].Checksum;
        if(record.Checksum!=0xffffffff && own!=0xffffffff && record.Checksum!=own) return false;
        const auto commands=static_cast<std::int32_t>(events::Event_Count(events::Scheduled_Field<void,0x0>(),player->Id));
        if(commands<record.Commands) { Debug_Printf("FrameSynchronizer waiting for player %ls. received_commands = %d, their_commands = %d\012",player->Name.c_str(),commands,record.Commands); return false; }
    }
    sync->LastTime=now; return true;
}
bool Can_Advance_Frame_SL(void* self,std::uint32_t now,std::int32_t* delay,std::uint8_t* command_wait) {
    return Schedule_Frame_SL(self,now,delay,command_wait,nullptr);
}
REIMPL_REPLACE(0x14027c5f0,leaf::Can_Advance_Frame_SL);

float Compute_Alignment_Income_SL(void* unused,void* object,void* breakdown) {
    (void)unused;
    auto* source=static_cast<IncomeObject*>(object);
    auto* player=::players::Native_Index_Lookup<IncomePlayer*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),source->Owner->Player);
    if(!player) return 0.0f;
    const float alignment=leaf::Value_If_Kind_Equals_Owner_BA(source->Type,player->Faction)**engine::config::Game_Constants_Field<float,0x57c>();
    const float opposition=leaf::Value_If_Kind_Differs_From_Owner_BA(source->Type,player->Faction)**engine::config::Game_Constants_Field<float,0x580>();
    const float count=source->Type?static_cast<float>(Int_From_Owner_Or_Object_Sub(source->Type,object)):0.0f;
    float income=0.0f;
    if(alignment>0.0f) income=count*alignment;
    else if(opposition>0.0f) income=-opposition*count;
    if(!breakdown) return income;
    auto* list=static_cast<IncomeList*>(breakdown);
    leaf_h::RecordKey key;
    Key_Init_From_Source(&key,object,1,0);
    if(!(income>0.0f) && !(income<0.0f)) {
        (void)Erase_Matching_Records_JL(breakdown,&key);
        Clear_Object_Key_Record(&key); return income;
    }
    const float duration=(-1.0f);
    std::int32_t expiry=0;
    if(duration>0.0f) {
        const auto base=Get_Registry_Value10();
        const float frames=Get_Global_Count_As_Float_RV()*duration+(0x1p-1f);
        expiry=static_cast<std::int32_t>(static_cast<std::int64_t>(frames))+base;
    } else if(duration==(-0x1p+0f)) expiry=-1;
    auto* found=list->Head->Next;
    for(;found!=list->Head;found=found->Next) if(!leaf_h::Record_Key_Not_Equal(&found->Key,&key)) break;
    const bool positive=income>0.0f;
    const auto text=positive?0x1408685b8ULL:0x1408685d8ULL;
    if(found!=list->Head) {
        found->Value=income; found->Expiry=expiry;
        found->Text=crc32_bytes_Entry(reimpl::at<const char>(text),positive?0x1b:0x1c,0);
    } else {
        leaf_h::RecordKey copied;
        Copy_Object_Key_Record_Entry(&copied,&key);
        const auto label=crc32_bytes_Entry(reimpl::at<const char>(text),positive?0x1b:0x1c,0);
        if(list->Size==0x3ffffffffffffffULL) { reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x1408182b0)); __assume(0); }
        auto* head=list->Head;
        auto* fresh=static_cast<IncomeNode*>(reimpl::call<void*>(0x140769c58,std::uint64_t{0x40}));
        fresh->Value=income; fresh->Expiry=expiry; fresh->Text=label;
        Copy_Object_Key_Record_Entry(&fresh->Key,&copied);
        ++list->Size;
        auto* previous=head->Previous; fresh->Previous=previous; fresh->Next=head; head->Previous=fresh; previous->Next=fresh;
        Clear_Object_Key_Record(&copied);
    }
    Clear_Object_Key_Record(&key);
    return income;
}
REIMPL_REPLACE(0x1403f4f90,leaf::Compute_Alignment_Income_SL);
} // namespace leaf

#include <bit>
#include <cmath>
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
namespace {
struct TargetObject;
struct TargetLink { std::uint8_t Pad[0x148]; TargetObject* Object; std::int32_t Id; };
struct TargetType { std::uint8_t Pad[0x4dc]; float Height; };
struct TargetObject {
    void** Vtable; std::uint8_t Pad8[0x70]; float Position[3]; float Angles[3];
    std::uint8_t Pad90[0x60]; TargetLink* Link; std::uint8_t Padf8[8];
    std::uint8_t Lookup[8]; std::uint8_t Pad108[0x190]; TargetType* Type;
    std::uint8_t Pad2a0[0x10]; TargetObject* Parent;
    std::uint8_t Pad2b8[0x6c]; std::int32_t WeaponIndex; std::uint8_t Pad328[0x1e];
    std::int8_t GridKind,Unknown347,Special;
};
struct TargetBehavior { void** Vtable; std::uint8_t Pad8[0x20]; TargetObject* Owner; };
struct WeaponType { std::uint8_t Pad[0x1fe8]; std::int32_t Kind; };
struct HardpointIndex { std::uint8_t Pad[0x18]; std::int32_t Index; };
struct Cell28 { std::uint8_t Data[28]; };
struct TargetGrid { std::int32_t Columns,Rows; float Width,Height,OffsetX,OffsetY; Cell28* Cells; };
static_assert(offsetof(TargetLink,Object)==0x148 && offsetof(TargetLink,Id)==0x150 && offsetof(TargetType,Height)==0x4dc);
static_assert(offsetof(TargetObject,Position)==0x78 && offsetof(TargetObject,Angles)==0x84 && offsetof(TargetObject,Link)==0xf0);
static_assert(offsetof(TargetObject,Lookup)==0x100 && offsetof(TargetObject,Type)==0x298 && offsetof(TargetObject,Parent)==0x2b0 && offsetof(TargetObject,WeaponIndex)==0x324);
static_assert(offsetof(TargetObject,GridKind)==0x346 && offsetof(TargetObject,Special)==0x348);
static_assert(offsetof(TargetBehavior,Owner)==0x28 && offsetof(WeaponType,Kind)==0x1fe8 && offsetof(HardpointIndex,Index)==0x18);
static_assert(sizeof(Cell28)==28 && offsetof(TargetGrid,Columns)==0 && offsetof(TargetGrid,Rows)==4 && offsetof(TargetGrid,Width)==8 && offsetof(TargetGrid,Height)==12 && offsetof(TargetGrid,OffsetX)==16 && offsetof(TargetGrid,OffsetY)==20 && offsetof(TargetGrid,Cells)==24);
// Slot signatures from call sites 14056744a/1405679ec and 1405679fd: rcx receiver, edx interface id; at the last site r8 holds its vtable.
void* Target_Interface_SL(TargetObject* object,std::uint32_t id,bool pass_table=false) {
    if(pass_table) return reinterpret_cast<void*(*)(void*,std::uint32_t,void**)>(object->Vtable[2])(object,id,object->Vtable);
    return reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[2])(object,id);
}
Cell28* Target_Cell_SL(float x,float y) {
    auto* grid=reinterpret_cast<TargetGrid*>(&engine::modes::Terrain_Grid());
    const auto column=static_cast<std::int32_t>((x+grid->OffsetX)/grid->Width);
    const auto row=static_cast<std::int32_t>((y+grid->OffsetY)/grid->Height);
    if(column<0 || column>=grid->Columns || row<0 || row>=grid->Rows) return nullptr;
    return reinterpret_cast<Cell28*>(reinterpret_cast<std::uintptr_t>(grid->Cells)+static_cast<std::intptr_t>(static_cast<std::int32_t>(row*grid->Columns+column))*28);
}
}
namespace leaf {
bool Team_Target_In_Range_SL(void* self,const float* from,void* target,void* hardpoint,const float* override_position) {
    auto* behavior=static_cast<TargetBehavior*>(self);
    auto* object=static_cast<TargetObject*>(target);
    if(!object) return false;
    float position[4];
    if(hardpoint) {
        auto* point=static_cast<float*>(Get_Attachment_Position_BU(object,position,static_cast<HardpointIndex*>(hardpoint)->Index));
        const float x=point[0],y=point[1],z=point[2]; position[0]=x; position[1]=y; position[2]=z;
    } else {
        if(Is_Below_Global_Threshold_RX(behavior->Owner->Type) && object->Special!=-1) {
            void* interface_object=Target_Interface_SL(object,0x16);
            void* contained=Nearest_Contained_Object_CF(interface_object,from);
            if(contained) {
                float zero[3]={0,0,0};
                // signature from call site 140567486: rcx=self, rdx=from, r8=contained, r9d=0, stack=zero triple; al returned.
                return reinterpret_cast<bool(*)(void*,const float*,void*,std::uint32_t,float*)>(behavior->Vtable[0x158/8])(self,from,contained,0,zero);
            }
        }
        position[0]=object->Position[0]; position[1]=object->Position[1]; position[2]=object->Position[2];
    }
    const bool overridden=override_position[0]!=0.0f || override_position[1]!=0.0f || override_position[2]!=0.0f;
    if(overridden) {
        position[2]=position[2]+(override_position[2]-position[2]);
        position[1]=position[1]+(override_position[1]-position[1]);
        position[0]=position[0]+(override_position[0]-position[0]);
    }
    float dx=position[0]-from[0],dy=position[1]-from[1];
    float delta[3]={dx,dy,0};
    // signature from call site 140567543: rcx=self, edx=weapon index, r8=vtable, rax weapon pointer.
    auto* weapon=reinterpret_cast<WeaponType*(*)(void*,std::int32_t,void**)>(behavior->Vtable[0x150/8])(self,behavior->Owner->WeaponIndex,behavior->Vtable);
    if(weapon && weapon->Kind==3) {
        float origin[3]={from[0],from[1],from[2]},speed=0;
        delta[0]=0; position[2]=position[2]+object->Type->Height;
        return Solve_Projectile_Launch_CG(weapon,origin,position,delta,&speed);
    }
    // signature from call site 1405675c9: rcx=self, xmm0 supplies range.
    float range=reinterpret_cast<float(*)(void*)>(behavior->Vtable[0x140/8])(self);
    auto* owner=behavior->Owner;
    if(!owner) return false;
    auto* link=owner->Link;
    // Lookup denotes the pointer field itself: the original loads [owner+0x100].
    void* lookup;
    std::memcpy(&lookup,owner->Lookup,8);
    if(link && link->Object && link->Id!=0 && lookup) {
        auto* linked=link->Object->Parent?link->Object->Parent:link->Object;
        auto* other=object->Parent?object->Parent:object;
        if(linked==other || (linked && !other)) {
            struct LookupHeader { std::uint64_t Unknown; std::uint8_t Entries[8]; };
            static_assert(offsetof(LookupHeader,Entries)==8);
            auto* source=Find_Entry_By_Id_38(static_cast<LookupHeader*>(lookup)->Entries,link->Id);
            if(source) {
                auto** table=*static_cast<void***>(source);
                // signatures from call sites 14056768a/1405676a0: rcx=source, rdx=vtable, xmm0 is radius.
                using Radius=float(*)(void*,void**);
                if(reinterpret_cast<Radius>(table[0xd8/8])(source,table)>0.0f) {
                    table=*static_cast<void***>(source);
                    range=reinterpret_cast<Radius>(table[0xd8/8])(source,table);
                    auto* next=link->Object;
                    if(object!=next) {
                        position[0]=position[0]+(next->Position[0]-object->Position[0]);
                        position[1]=position[1]+(next->Position[1]-object->Position[1]);
                        position[2]=position[2]+(next->Position[2]-object->Position[2]);
                        dx=position[0]-from[0]; dy=position[1]-from[1]; object=link->Object;
                        delta[0]=dx; delta[1]=dy;
                    }
                }
            }
        }
    }
    if(dx==0.0f && dy==0.0f) return true;
    float extent;
    if(object->GridKind!=-1 && !overridden) {
        Normalize_Vector3_Fast_BP(delta);
        const float step_x=delta[0]*20.0f,step_y=delta[1]*20.0f,step_z=delta[2];
        auto* cell=Target_Cell_SL(position[0]-step_x,position[1]-step_y);
        while(cell) {
            if(!reimpl::original<bool(*)(void*,void*)>(0x14059efa0)(cell,object)) break;
            position[0]=position[0]-step_x; position[1]=position[1]-step_y; position[2]=position[2]-step_z*20.0f;
            cell=Target_Cell_SL(position[0]-step_x,position[1]-step_y);
        }
        auto* grid=reinterpret_cast<TargetGrid*>(&engine::modes::Terrain_Grid());
        dx=static_cast<float>(static_cast<std::int32_t>((position[0]+grid->OffsetX)/grid->Width))*grid->Width-from[0];
        dy=static_cast<float>(static_cast<std::int32_t>((position[1]+grid->OffsetY)/grid->Height))*grid->Height-from[1];
        extent=foundation::Square_Root((0x1.9p+7f));
    } else {
        void* team=Target_Interface_SL(object,0x16);
        void* member=Target_Interface_SL(object,1,true);
        if(team && member) {
            auto** table=*static_cast<void***>(member);
            // signature from call site 140567a11: rcx=member, rdx=vtable, al predicate.
            if(reinterpret_cast<bool(*)(void*,void**)>(table[0x230/8])(member,table)) {
                range=range+10.0f;
                const float distance=foundation::Square_Root(dy*dy+dx*dx);
                return range>=distance;
            }
        }
        Degrees_To_Cos_Sin_LB_Entry(object->Angles,delta);
        float nx=-dx,ny=-dy;
        const float squared=nx*nx+ny*ny;
        if(squared>0.0f) {
            const auto bits=std::bit_cast<std::int32_t>(squared);
            float inverse=std::bit_cast<float>(std::int32_t{0x5f375a86}-(bits>>1));
            const float half=squared*0.5f;
            inverse=inverse*(1.5f-(half*inverse)*inverse);
            inverse=inverse*(1.5f-(half*inverse)*inverse);
            nx=nx*inverse; ny=inverse*ny;
        }
        if(hardpoint) extent=GameObject_Get_Bounds_Radius_OV(object);
        else {
            const float dot=std::fabs(delta[0]*nx+delta[1]*ny);
            extent=(dot>0.7071f?collision::Collision_Object_Width:collision::Collision_Object_Height)(object);
        }
    }
    range=range+extent;
    const float distance=foundation::Square_Root(dy*dy+dx*dx);
    return range>=distance;
}
REIMPL_REPLACE(0x1405673b0,leaf::Team_Target_In_Range_SL);
} // namespace leaf
