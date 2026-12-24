#include "game/render/trade_routes.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/foundation/string_case.hpp"
#include "game/render/terrain_rendering.hpp"
#include "game/net/network_statistics.hpp"
// Original names unknown; recovered from the assigned x64 routines.
#include "game/timing/clock.hpp"
#include "core/hook.hpp"
#include "game/ui/listbox.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_js/leaf_api_js.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_sh/leaf_api_sh.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_sp/leaf_api_sp.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <windows.h>

namespace {
using game_stl::String;
template<std::size_t N> struct Storage { std::uint8_t Bytes[N]; };
using Record80 = Storage<0x50>;
using Record144 = Storage<0x90>;
using Record72 = Storage<0x48>;
static_assert(sizeof(Record80)==0x50 && sizeof(Record144)==0x90 && sizeof(Record72)==0x48);
// Keyed text records loaded by 14037c5b0, vector member at +28.
struct KeyedText { String Text; std::int32_t Key; std::uint32_t Padding; };
static_assert(offsetof(KeyedText,Text)==0 && offsetof(KeyedText,Key)==0x20 && sizeof(KeyedText)==0x28);
struct TextOwner { std::uint8_t Pad[0x28]; game_stl::Vector<KeyedText> Entries; };
static_assert(offsetof(TextOwner,Entries)==0x28);
std::uint64_t Growth_SU(std::uint64_t capacity,std::uint64_t count,std::uint64_t limit,bool saturate) {
    if(capacity>limit-capacity/2) {
        if(saturate) return limit;
        leaf::Throw_Bad_Array_New_Length_Entry();
    }
    const auto result=std::max(count,capacity+capacity/2);
    if(result>limit) leaf::Throw_Bad_Array_New_Length_Entry();
    return result;
}
void Destroy80_SU(void* p) { engine::ui::Destroy_Listbox_Column(p); }
void Copy80_SU(void* d,const void* s) { engine::ui::Copy_Listbox_Column(d,s); }
// TextureRectClass slot 0, signature from call site 1401c9f77: rcx element, edx zero flags.
void Destroy144_SU(void* p) { (*static_cast<void*(***)(void*,std::uint32_t)>(p))[0](p,0); }
}
namespace leaf {
bool Load_Keyed_Text_SU(void* object,void* input) {
    if(!input) return false;
    auto* reader=static_cast<ChunkReaderClass*>(input);
    auto* owner=static_cast<TextOwner*>(object);
    bool success=true;
    if(reader->Open_Chunk()) do {
        const auto id=reader->Cur_Chunk_Id();
        if(id==4) {
            if(reader->Open_Micro_Chunk()) do {
                const auto micro=reader->Cur_Micro_Chunk_Id();
                if(micro==4 || micro==5) {
                    std::uint64_t saved=0;
                    const bool read=reader->Read(&saved,8,nullptr);
                    success=static_cast<bool>(success & read);
                    foundation::register_saved_identity(saved,reinterpret_cast<std::uint64_t>(object));
                }
                reader->Close_Micro_Chunk();
            } while(reader->Open_Micro_Chunk());
        } else if(id==2) {
            if(reader->Open_Chunk()) do {
                if(reader->Cur_Chunk_Id()==3) {
                    String text; text.Pointer=nullptr; game_stl::Construct_Empty(&text);
                    std::int32_t key=0;
                    if(reader->Open_Micro_Chunk()) do {
                        const auto micro=reader->Cur_Micro_Chunk_Id();
                        if(micro==2) reader->Read_String(reinterpret_cast<std::string*>(&text),nullptr);
                        else if(micro==3) reader->Read(&key,4,nullptr);
                        reader->Close_Micro_Chunk();
                    } while(reader->Open_Micro_Chunk());
                    if(text.Size && key) {
                        KeyedText copy{};
                        copy.Text.Size=text.Size;
                        if(text.Size<16) { std::memcpy(copy.Text.Buffer,text.c_str(),16); copy.Text.Capacity=15; }
                        else {
                            copy.Text.Capacity=std::min(text.Size|15ULL,0x7fffffffffffffffULL);
                            copy.Text.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(copy.Text.Capacity+1));
                            std::memmove(copy.Text.Pointer,text.c_str(),text.Size+1);
                        }
                        copy.Key=key;
                        auto& v=owner->Entries;
                        if(v.Last!=v.End) {
                            v.Last->Text.Pointer=nullptr; v.Last->Text.Size=0; v.Last->Text.Capacity=0;
                            v.Last->Text=copy.Text; game_stl::Construct_Empty(&copy.Text);
                            v.Last->Key=copy.Key; ++v.Last;
                        } else Insert_Keyed_Text_Reallocate_SQ(&v,v.Last,&copy);
                        game_stl::Tidy(&copy.Text);
                    }
                    game_stl::Tidy(&text);
                }
                reader->Close_Chunk();
            } while(reader->Open_Chunk());
        }
        reader->Close_Chunk();
    } while(reader->Open_Chunk());
    return success;
}
REIMPL_REPLACE(0x14037c5b0,leaf::Load_Keyed_Text_SU);

void* Insert_Record80_SU(void* object,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<Record80>*>(object);
    auto* pos=static_cast<Record80*>(position);
    const auto index=pos-v->First, size=v->Last-v->First;
    constexpr std::uint64_t limit=0x333333333333333;
    if(size==limit) Throw_Container_Length_RX();
    const auto capacity=Growth_SU(v->capacity(),static_cast<std::uint64_t>(size)+1,limit,true);
    auto* block=static_cast<Record80*>(Allocate_Count_Records_80_IY(v,capacity));
    auto* inserted=block+index;
    auto* cleanup_first=inserted+1;
    auto* cleanup_last=inserted+1;
    try {
        Copy80_SU(inserted,value); cleanup_first=inserted;
        auto* out=block;
        try {
            for(auto* p=v->First,*end=(pos==v->Last?v->Last:pos);p!=end;++p,++out) Copy80_SU(out,p);
        } catch(...) { for(auto* p=block;p!=out;++p) Destroy80_SU(p); throw; }
        cleanup_first=block;
        if(pos!=v->Last) {
            out=inserted+1;
            try { for(auto* p=pos,*end=v->Last;p!=end;++p,++out) Copy80_SU(out,p); }
            catch(...) { for(auto* p=inserted+1;p!=out;++p) Destroy80_SU(p); throw; }
        }
    } catch(...) {
        // Catch funclet 1407e25e0: destroy constructed interval, free capacity, rethrow.
        for(auto* p=cleanup_first;p!=cleanup_last;++p) Destroy80_SU(p);
        game_stl::Deallocate_Bytes(block,capacity*sizeof(Record80)); throw;
    }
    if(v->First) {
        for(auto* p=v->First,*end=v->Last;p!=end;++p) Destroy80_SU(p);
        game_stl::Deallocate_Bytes(v->First,v->capacity()*sizeof(Record80));
    }
    v->First=block; v->Last=block+size+1; v->End=block+capacity;
    return inserted;
}
REIMPL_REPLACE(0x140025210,leaf::Insert_Record80_SU);

void* Insert_TextureRect_SU(void* object,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<Record144>*>(object);
    auto* pos=static_cast<Record144*>(position);
    const auto index=pos-v->First, size=v->Last-v->First;
    constexpr std::uint64_t limit=0x1c71c71c71c71c7;
    if(size==limit) Throw_Container_Length_RX();
    const auto capacity=Growth_SU(v->capacity(),static_cast<std::uint64_t>(size)+1,limit,true);
    auto* block=static_cast<Record144*>(Allocate_Records144_LL(v,capacity));
    auto* inserted=block+index;
    auto* cleanup_first=inserted+1;
    try {
        TextureRectClass_Copy_NT(inserted,value); cleanup_first=inserted;
        auto* out=block;
        try { for(auto* p=v->First,*end=(pos==v->Last?v->Last:pos);p!=end;++p,++out) TextureRectClass_Copy_NT(out,p); }
        catch(...) { for(auto* p=block;p!=out;++p) Destroy144_SU(p); throw; }
        cleanup_first=block;
        if(pos!=v->Last) {
            out=inserted+1;
            try { for(auto* p=pos,*end=v->Last;p!=end;++p,++out) TextureRectClass_Copy_NT(out,p); }
            catch(...) { for(auto* p=inserted+1;p!=out;++p) Destroy144_SU(p); throw; }
        }
    } catch(...) {
        // Catch funclet 1407e3490, same constructed interval and capacity cleanup.
        for(auto* p=cleanup_first;p!=inserted+1;++p) Destroy144_SU(p);
        game_stl::Deallocate_Bytes(block,capacity*sizeof(Record144)); throw;
    }
    TextureRect_Reset_Storage_NF(v,block,static_cast<std::uint64_t>(size)+1,capacity);
    return inserted;
}
REIMPL_REPLACE(0x1401c9de0,leaf::Insert_TextureRect_SU);

void* Insert_Qword_SU(void* object,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<std::uint64_t>*>(object);
    auto* pos=static_cast<std::uint64_t*>(position);
    const auto index=pos-v->First, size=v->Last-v->First;
    if(size==0x1fffffffffffffff) Throw_Container_Length_RX();
    const auto capacity=Growth_SU(v->capacity(),static_cast<std::uint64_t>(size)+1,0x1fffffffffffffff,false);
    auto* block=static_cast<std::uint64_t*>(game_stl::Allocate_Bytes(capacity*8));
    auto* inserted=block+index; *inserted=*static_cast<const std::uint64_t*>(value);
    auto* out=block;
    for(auto* p=v->First,*end=(pos==v->Last?v->Last:pos);p!=end;++p) *out++=*p;
    if(pos!=v->Last) { out=inserted+1; for(auto* p=pos,*end=v->Last;p!=end;++p) *out++=*p; }
    if(v->First) game_stl::Deallocate_Bytes(v->First,v->capacity()*8);
    v->First=block; v->Last=block+size+1; v->End=block+capacity;
    return inserted;
}
REIMPL_REPLACE(0x140298770,leaf::Insert_Qword_SU);

std::uintptr_t Grow_Three_Vector_Records_SU(void* object,std::uint64_t count,const std::uint8_t* tag) {
    auto* v=static_cast<game_stl::Vector<Record72>*>(object);
    constexpr std::uint64_t limit=0x38e38e38e38e38e;
    if(count>limit) Throw_Container_Length_RX();
    const auto size=v->size(), capacity=Growth_SU(v->capacity(),count,limit,false);
    auto* block=static_cast<Record72*>(game_stl::Allocate_Bytes(capacity*sizeof(Record72)));
    // The original loads *tag into r9 for 1401a1e00; its recovered three-argument
    // constructor does not read that position. Keep the input in the entry signature.
    (void)tag;
    auto* tail=block+size;
    auto* end=tail;
    try {
        end=static_cast<Record72*>(Construct_Three_Vector_Range_LL(v,tail,count-size));
        Move_Three_Vector_Records_KW(v,v->First,v->Last,block);
    } catch(...) {
        // Catch funclet 1407e3320: only the newly constructed tail is owned here.
        Destroy_Three_Vector_Range_KO(tail,end);
        game_stl::Deallocate_Bytes(block,capacity*sizeof(Record72)); throw;
    }
    if(v->First) { Destroy_Three_Vector_Range_KO(v->First,v->Last); game_stl::Deallocate_Bytes(v->First,v->capacity()*sizeof(Record72)); }
    v->First=block; v->Last=block+count; v->End=block+capacity;
    return reinterpret_cast<std::uintptr_t>(v->End);
}
REIMPL_REPLACE(0x1401a1820,leaf::Grow_Three_Vector_Records_SU);

std::uintptr_t Grow_Filled_Qwords_SU(void* object,std::uint64_t count,const std::uint64_t* value) {
    auto* v=static_cast<game_stl::Vector<std::uint64_t>*>(object);
    if(count>0x1fffffffffffffff) Throw_Container_Length_RX();
    const auto size=v->size(),capacity=Growth_SU(v->capacity(),count,0x1fffffffffffffff,false);
    auto* block=static_cast<std::uint64_t*>(game_stl::Allocate_Bytes(capacity*8));
    if(*value==0) std::memset(block+size,0,(count-size)*8);
    else for(auto* p=block+size; p!=block+count;++p) *p=*value;
    std::memmove(block,v->First,reinterpret_cast<std::uintptr_t>(v->Last)-reinterpret_cast<std::uintptr_t>(v->First));
    if(v->First) game_stl::Deallocate_Bytes(v->First,v->capacity()*8);
    v->First=block; v->Last=block+count; v->End=block+capacity;
    return reinterpret_cast<std::uintptr_t>(v->End);
}
REIMPL_REPLACE(0x14072c300,leaf::Grow_Filled_Qwords_SU);

std::uintptr_t Grow_Zero_Bytes_SU(void* object,std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<std::uint8_t>*>(object);
    constexpr std::uint64_t limit=0x7fffffffffffffff;
    if(count>limit) Throw_Container_Length_RX();
    const auto size=v->size(),capacity=Growth_SU(v->capacity(),count,limit,true);
    auto* block=static_cast<std::uint8_t*>(game_stl::Allocate_Bytes(capacity));
    std::memset(block+size,0,count-size);
    std::memmove(block,v->First,reinterpret_cast<std::uintptr_t>(v->Last)-reinterpret_cast<std::uintptr_t>(v->First));
    if(v->First) game_stl::Deallocate_Bytes(v->First,v->capacity());
    v->First=block; v->Last=block+count; v->End=block+capacity;
    return reinterpret_cast<std::uintptr_t>(v->End);
}
REIMPL_REPLACE(0x140079c50,leaf::Grow_Zero_Bytes_SU);

void* Grow_Qword_Copy_SU(void* object,std::uint64_t count,const std::uint64_t* value) {
    auto* v=static_cast<game_stl::Vector<std::uint64_t>*>(object);
    if(count>0x1fffffffffffffff) Throw_Container_Length_RX();
    const auto size=v->size(),capacity=Growth_SU(v->capacity(),count,0x1fffffffffffffff,true);
    auto* block=static_cast<std::uint64_t*>(Allocate_Count_Qwords_IY(v,capacity));
    for(auto* p=block+size;p!=block+count;++p) *p=*value;
    auto* out=block;
    for(auto* p=v->First,*end=v->Last;p!=end;++p) *out++=*p;
    return Reset_Vector_Qwords_IY(v,block,count,capacity);
}
REIMPL_REPLACE(0x140663400,leaf::Grow_Qword_Copy_SU);
} // namespace leaf

namespace {
// Owned-pointer records destroyed through 1404c4770; three qwords per element.
struct Owned24 { void* Object; std::uint64_t Other[2]; };
static_assert(sizeof(Owned24)==0x18 && offsetof(Owned24,Object)==0);
// Lua record fields initialized by 1406c63f0, matching its 0x50 stride.
struct Lua80 { std::uint64_t Words[5]; std::uint32_t Count; std::uint8_t Pad2c[12]; std::uint8_t Enabled; std::uint8_t Pad39[7]; std::uint64_t Pointer; std::uint8_t Pad48[8]; };
static_assert(sizeof(Lua80)==0x50 && offsetof(Lua80,Words)==0 && offsetof(Lua80,Count)==0x28 && offsetof(Lua80,Enabled)==0x38 && offsetof(Lua80,Pointer)==0x40);
struct KeyString48 { std::uint64_t Key; String Text; std::uint8_t Flag; std::uint8_t Pad[7]; };
static_assert(sizeof(KeyString48)==0x30 && offsetof(KeyString48,Key)==0 && offsetof(KeyString48,Text)==8 && offsetof(KeyString48,Flag)==0x28);
struct Triple { float X,Y,Z; };
static_assert(sizeof(Triple)==12 && offsetof(Triple,X)==0 && offsetof(Triple,Y)==4 && offsetof(Triple,Z)==8);
struct TripleOwner { std::uint64_t Unknown; std::uint8_t Dirty; std::uint8_t Pad[7]; game_stl::Vector<Triple> Points; };
static_assert(offsetof(TripleOwner,Dirty)==8 && offsetof(TripleOwner,Points)==0x10);
struct RefObject { std::uint8_t Pad[0x40]; void* Reference; };
static_assert(offsetof(RefObject,Reference)==0x40);
// Ordered tree, the key/value member differs from the CRC tree below.
struct TreeNode { TreeNode* Left; TreeNode* Parent; TreeNode* Right; std::uint8_t Color,Nil; std::uint8_t Pad[2]; std::uint32_t Key; std::uint32_t Value; std::uint32_t Tail; };
static_assert(offsetof(TreeNode,Left)==0 && offsetof(TreeNode,Parent)==8 && offsetof(TreeNode,Right)==0x10 && offsetof(TreeNode,Color)==0x18 && offsetof(TreeNode,Nil)==0x19 && offsetof(TreeNode,Key)==0x1c && offsetof(TreeNode,Value)==0x20 && sizeof(TreeNode)==0x28);
struct Tree { TreeNode* Head; std::uint64_t Size; };
static_assert(offsetof(Tree,Head)==0 && offsetof(Tree,Size)==8);
struct TreeLocation { TreeNode* Parent; std::uint32_t Left; std::uint32_t Pad; };
static_assert(sizeof(TreeLocation)==16);
struct CrcNode { CrcNode* Left; CrcNode* Parent; CrcNode* Right; std::uint8_t Color,Nil; std::uint8_t Pad[6]; std::uint32_t Key; std::uint32_t Pad24; void* Line; };
static_assert(offsetof(CrcNode,Left)==0 && offsetof(CrcNode,Parent)==8 && offsetof(CrcNode,Right)==0x10 && offsetof(CrcNode,Nil)==0x19 && offsetof(CrcNode,Key)==0x20 && offsetof(CrcNode,Line)==0x28);
struct LineOwner { std::uint8_t Pad[0x30]; CrcNode* Head; };
static_assert(offsetof(LineOwner,Head)==0x30);
struct HashNode { HashNode* Next; HashNode* Previous; void* Key; };
static_assert(offsetof(HashNode,Previous)==8 && offsetof(HashNode,Key)==0x10);
struct HashBucket { HashNode* First; HashNode* Last; };
struct Hash { std::uint64_t Unknown; HashNode* Head; std::uint64_t Size; HashBucket* Buckets; void* End; void* Capacity; std::uint64_t Mask; };
static_assert(offsetof(Hash,Head)==8 && offsetof(Hash,Buckets)==0x18 && offsetof(Hash,Mask)==0x30);
struct Registered48 { std::uint8_t Name[16]; String Text; };
static_assert(sizeof(Registered48)==0x30 && offsetof(Registered48,Name)==0 && offsetof(Registered48,Text)==0x10);
struct Named40 { std::uint32_t Key; std::uint32_t Pad; std::uint8_t Names[0x20]; };
static_assert(sizeof(Named40)==0x28 && offsetof(Named40,Key)==0 && offsetof(Named40,Names)==8);
}
namespace leaf {
std::uintptr_t Reset_Owned24_Capacity_SU(void* object,std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<Owned24>*>(object);
    constexpr std::uint64_t limit=0xaaaaaaaaaaaaaaa;
    if(count>limit) Throw_Container_Length_RX();
    const auto capacity=Growth_SU(v->capacity(),count,limit,true);
    if(v->First) {
        for(auto* p=v->First,*end=v->Last;p!=end;++p) Release_Owned_Pointer_Base(&p->Object);
        game_stl::Deallocate_Bytes(v->First,v->capacity()*sizeof(Owned24));
        v->First=nullptr; v->Last=nullptr; v->End=nullptr;
    }
    auto* block=static_cast<Owned24*>(game_stl::Allocate_Bytes(capacity*sizeof(Owned24)));
    v->First=block; v->Last=block; v->End=block+capacity;
    return reinterpret_cast<std::uintptr_t>(v->End);
}
REIMPL_REPLACE(0x140379290,leaf::Reset_Owned24_Capacity_SU);

// Callers 1406c1495, 1404df2ee, 1404df517, 140653df7, 1406580a0,
// 14001fb03 and 14001fd07 ignore the results of the following resize helpers.
void Resize_Lua80_SU(void* object,std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<Lua80>*>(object);
    const auto size=v->size(); auto* last=v->Last;
    if(count<size) { auto* end=v->First+count; Destroy_Lua_Record_Range_MC(end,last); v->Last=end; }
    else if(count>size) {
        if(count>v->capacity()) { Resize_LuaRecord80_Reallocate_SS(v,count); return; }
        for(auto n=count-size;n;--n,++last) {
            for(auto& word:last->Words) word=0;
            last->Count=0; last->Enabled=1; last->Pointer=0;
        }
        Destroy_Lua_Record_Range_MC(last,last); v->Last=last;
    }
}
REIMPL_REPLACE(0x1406c63f0,leaf::Resize_Lua80_SU);

void Resize_Key_String_SU(void* object,std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<KeyString48>*>(object);
    const auto size=v->size(); auto* last=v->Last;
    if(count<size) {
        auto* end=v->First+count;
        for(auto* p=end;p!=last;++p) foundation::Destroy_Value_String8(p);
        v->Last=end;
    } else if(count>size) {
        if(count>v->capacity()) { Grow_Keyed_String_Vector_SQ(v,count); return; }
        for(auto n=count-size;n;--n,++last) {
            last->Key=0; last->Text.Pointer=nullptr; game_stl::Construct_Empty(&last->Text); last->Flag=0;
        }
        v->Last=last;
    }
}
REIMPL_REPLACE(0x1404e0a30,leaf::Resize_Key_String_SU);

void Resize_Triple_Vectors_SU(void* object,std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<game_stl::Vector<std::uint8_t>>*>(object);
    const auto size=v->size(); auto* last=v->Last;
    if(count<size) { auto* end=v->First+count; Destroy_Span18_Range_Entry(end,last); v->Last=end; }
    else if(count>size) {
        if(count>v->capacity()) { Resize_Triples_SI(v,count); return; }
        for(auto n=count-size;n;--n,++last) { last->First=nullptr; last->Last=nullptr; last->End=nullptr; }
        Destroy_Span18_Range_Entry(last,last); v->Last=last;
    }
}
REIMPL_REPLACE(0x1406598b0,leaf::Resize_Triple_Vectors_SU);

void Resize_References_SU(void* object,std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<RefObject*>*>(object);
    auto* last=v->Last; const auto size=v->size();
    if(count<size) {
        auto* end=v->First+count;
        for(auto* p=end;p!=last;++p) if(*p) {
            void* ref=&(*p)->Reference;
            // Signature from call site 140022a69: rcx adjusted smart-pointer receiver only.
            (*static_cast<void(***)(void*)>(ref))[1](ref);
        }
        v->Last=end;
    } else if(count>size) {
        if(count>v->capacity()) { Grow_Zero_References_SH(v,count); return; }
        if(count-size) { std::memset(last,0,(count-size)*8); last+=count-size; }
        v->Last=last;
    }
}
REIMPL_REPLACE(0x140022a20,leaf::Resize_References_SU);

void* Clone_Named_Line_SU(void* object,const void* name) {
    const auto* text=static_cast<const String*>(name);
    char upper[256];
    const char* source=text->c_str(); char* out=upper;
    do { *out++=*source; } while(*source++);
    foundation::Uppercase(upper);
    std::uint64_t length=0; while(upper[length]) ++length;
    const auto crc=crc32_bytes_Entry(upper,static_cast<std::uint32_t>(length),0);
    auto* head=static_cast<LineOwner*>(object)->Head;
    auto* candidate=head;
    for(auto* p=head->Parent;!p->Nil;) {
        if(p->Key<crc) p=p->Right;
        else { candidate=p; p=p->Left; }
    }
    if(!candidate->Nil && crc>=candidate->Key && candidate!=head && candidate->Line)
        // Allocate_And_Construct_With reads only rcx (1405c29e6); loop's rdx/r8 are unused.
        return engine::graphics::Allocate_Trade_Line_Copy(candidate->Line);
    Debug_Printf("Warning: TradeRouteLineListClass::Get_Line() - Could not find line \"%i.\"\012",text->c_str()); return nullptr;
}
REIMPL_REPLACE(0x140467640,leaf::Clone_Named_Line_SU);

std::uint32_t* Get_Or_Insert_Uint_SU(void* object,const std::uint32_t* key) {
    auto* tree=static_cast<Tree*>(object);
    auto* head=tree->Head; auto* node=head->Parent; auto* candidate=head;
    TreeLocation location{node,0,0};
    while(!node->Nil) {
        location.Parent=node;
        if(node->Key>=*key) { candidate=node; location.Left=1; node=node->Left; }
        else { location.Left=0; node=node->Right; }
    }
    if(candidate->Nil || *key<candidate->Key) {
        if(tree->Size==0x666666666666666) Throw_Vector_Too_Long_RZ();
        auto* created=static_cast<TreeNode*>(game_stl::Game_New(0x28));
        created->Key=*key; created->Value=0;
        created->Left=head; created->Parent=head; created->Right=head; created->Color=0; created->Nil=0;
        candidate=static_cast<TreeNode*>(Insert_Tree_Node_QI(tree,&location,created));
    }
    return &candidate->Value;
}
REIMPL_REPLACE(0x1404b6a10,leaf::Get_Or_Insert_Uint_SU);

void Append_Point_SU(void* object,float x,float y) {
    auto* owner=static_cast<TripleOwner*>(object);
    owner->Dirty=0; auto& v=owner->Points;
    auto* position=v.Last;
    Triple point{x,y,0};
    if(v.Last==v.End) { Insert_Triple_Reallocate_SN(&v,position,&point); return; }
    // Both saved insertion position and current end are loaded from +18; the append path is taken.
    v.Last->X=x; v.Last->Y=y; v.Last->Z=0; ++v.Last;
}
REIMPL_REPLACE(0x1402c7380,leaf::Append_Point_SU);

void* Find_Obfuscated_Key_SU(void* object,void** result,void* const* key) {
    auto* map=static_cast<Hash*>(object);
    const auto bucket=map->Mask & Get_Obfuscated_Id_SC(map,*key);
    auto* node=map->Buckets[bucket].Last;
    if(node!=map->Head) {
        auto* first=map->Buckets[bucket].First;
        while(Compare_Record_Order_RY(map,*key,node->Key)) {
            if(node==first) { *result=map->Head; return result; }
            node=node->Previous;
        }
        if(!Compare_Record_Order_RY(map,node->Key,*key)) { *result=node; return result; }
    }
    *result=map->Head; return result;
}
REIMPL_REPLACE(0x1406be900,leaf::Find_Obfuscated_Key_SU);

std::uintptr_t Append_Registered_String_SU(void* object,void* value) {
    auto* v=static_cast<game_stl::Vector<Registered48>*>(object);
    auto* source=static_cast<Registered48*>(value);
    auto* last=v->Last;
    if(last==v->End) return reinterpret_cast<std::uintptr_t>(Insert_NameString48_Reallocate_SS(v,last,source));
    Copy_Registered_String_QE(last,source);
    last->Text.Pointer=nullptr; last->Text.Size=0; last->Text.Capacity=0;
    // Two 16-byte moves, then reset source; source/destination may alias.
    std::memmove(last->Text.Buffer,source->Text.Buffer,16);
    last->Text.Size=source->Text.Size; last->Text.Capacity=source->Text.Capacity;
    game_stl::Construct_Empty(&source->Text); ++v->Last;
    return 0; // xor eax,eax at 14051f8b7 remains the no-grow result.
}
REIMPL_REPLACE(0x14051f890,leaf::Append_Registered_String_SU);

void* Append_Name_Record_SU(void* object,void* value) {
    auto* v=static_cast<game_stl::Vector<Named40>*>(object);
    auto* source=static_cast<Named40*>(value);
    auto* last=v->Last;
    if(last==v->End) return Insert_NameRecord40_Reallocate_SS(v,last,source);
    last->Key=source->Key;
    void* result=Construct_NameRef_Vector_Compare_Then_Register(last->Names,source->Names);
    ++v->Last; return result;
}
REIMPL_REPLACE(0x14051f790,leaf::Append_Name_Record_SU);



std::uintptr_t Draw_Stream_Passes_SU(std::int32_t stream,std::uint32_t first,std::int32_t indices,std::uint32_t start_index,std::uint32_t vertex_count,std::uint32_t primitive_count,std::int32_t primitive,void* effect) {
    return Draw_Stream_Passes_SQ(stream,first,indices,start_index,vertex_count,primitive_count,primitive,effect);
}
REIMPL_REPLACE(0x14013d750,leaf::Draw_Stream_Passes_SU);
}

namespace {
struct ThreadRecord { void* Thread; std::uint32_t Id; std::uint32_t Pad; };
static_assert(sizeof(ThreadRecord)==16 && offsetof(ThreadRecord,Id)==8);
struct ThreadState { void* Vtable; volatile std::uint8_t Running,Exited; std::uint8_t Pad[6]; const char* Name; HANDLE Handle; std::uint32_t Id; };
static_assert(offsetof(ThreadState,Running)==8 && offsetof(ThreadState,Exited)==9 && offsetof(ThreadState,Name)==0x10 && offsetof(ThreadState,Handle)==0x18 && offsetof(ThreadState,Id)==0x20);
struct ThreadList { ThreadRecord* Data; std::int32_t Count; std::uint32_t Flags; };
static_assert(offsetof(ThreadList,Data)==0 && offsetof(ThreadList,Count)==8 && offsetof(ThreadList,Flags)==0xc);
struct MutexState { HANDLE Handle; const char* Owner; };
static_assert(offsetof(MutexState,Handle)==0 && offsetof(MutexState,Owner)==8);
struct PacketHandler { std::uint8_t Pad[0x98]; void* Transport; std::uint8_t PadA0[0x30]; MutexState Mutex; };
static_assert(offsetof(PacketHandler,Transport)==0x98 && offsetof(PacketHandler,Mutex)==0xd0);
struct Packet { std::uint8_t Pad[0x10]; std::int32_t Length; std::uint8_t Pad14[0x4c]; void* ReferenceVtable; std::uint8_t Pad68[0x10]; std::uint32_t Retries; std::uint32_t Pad7c; std::uint32_t Sequence; std::uint32_t Pad84; std::uint32_t Sent,Resent; std::uint8_t Pad90[8]; std::uint64_t Address; };
static_assert(offsetof(Packet,Length)==0x10 && offsetof(Packet,ReferenceVtable)==0x60 && offsetof(Packet,Retries)==0x78 && offsetof(Packet,Sequence)==0x80 && offsetof(Packet,Sent)==0x88 && offsetof(Packet,Resent)==0x8c && offsetof(Packet,Address)==0x98);
struct PacketNode { PacketNode* Next; PacketNode* Previous; Packet* Value; };
static_assert(sizeof(PacketNode)==0x18 && offsetof(PacketNode,Next)==0 && offsetof(PacketNode,Previous)==8 && offsetof(PacketNode,Value)==0x10);
struct Sequencer { std::uint64_t Address; void* Handler; PacketNode* Head; std::uint64_t Count; std::uint8_t Pad20[0x48]; std::uint32_t Sequence; std::uint8_t Pad6c[0x4c]; CRITICAL_SECTION Critical; std::uint8_t PadE0[0x28]; std::uint8_t (*Callback)(std::uint32_t,void*); void* Context; std::uint8_t Disabled,Unreachable; };
static_assert(offsetof(Sequencer,Address)==0 && offsetof(Sequencer,Handler)==8 && offsetof(Sequencer,Head)==0x10 && offsetof(Sequencer,Count)==0x18 && offsetof(Sequencer,Sequence)==0x68 && offsetof(Sequencer,Critical)==0xb8 && offsetof(Sequencer,Callback)==0x108 && offsetof(Sequencer,Context)==0x110 && offsetof(Sequencer,Disabled)==0x118 && offsetof(Sequencer,Unreachable)==0x119);
struct TerrainRenderer { std::uint8_t Pad[0xc0]; void* Normal; std::uint8_t PadC8[0x58]; void** First; void** Last; std::uint8_t Pad130[0x2d8]; void* Alternate; std::uint8_t Enabled; };
static_assert(offsetof(TerrainRenderer,Normal)==0xc0 && offsetof(TerrainRenderer,First)==0x120 && offsetof(TerrainRenderer,Last)==0x128 && offsetof(TerrainRenderer,Alternate)==0x408 && offsetof(TerrainRenderer,Enabled)==0x410);
struct RenderInput { std::uint8_t Pad[0x1c]; std::uint32_t Kind; };
static_assert(offsetof(RenderInput,Kind)==0x1c);
struct StoryOwner { std::uint8_t Pad[0x2a34]; std::uint8_t Enabled; };
static_assert(offsetof(StoryOwner,Enabled)==0x2a34);
struct Ability { void* Vtable; std::uint8_t Pad8[0x10]; String Name; std::uint8_t Pad38[4]; std::uint32_t Activation; std::uint8_t Pad40; std::uint8_t Flag; std::uint8_t Pad42[0x13a]; float Detection; };
static_assert(offsetof(Ability,Name)==0x18 && offsetof(Ability,Activation)==0x3c && offsetof(Ability,Flag)==0x41 && offsetof(Ability,Detection)==0x17c);
}
namespace leaf {








std::uintptr_t Render_Terrain_Passes_SU(void* object,void* input,void* argument) {
    return engine::graphics::Render_Terrain_Passes(object,input,argument);
}

void Flash_Type_Command_Button_SU(void* object,void* type) {
    if(!static_cast<StoryOwner*>(object)->Enabled) return;
    for(std::int32_t index=0x2df;index<=0x2ff;++index) {
        auto* component=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(index));
        if(!component || leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(component))) continue;
        auto* game_object=reinterpret_cast<void*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(component),0));
        if(!game_object || GameObject_Get_Effective_Type_OV(game_object)!=type) continue;
        Debug_Printf("STORY REWARD - Flashing command bar component %s\012",Text_CStr_Or_Null_Entry(component));
        // Signature from call site 1402f50a9: rcx component, dl=1, r8d=0,
        // xmm3=0.5f, stack dword=6. Slot 36 (+120), no result consumed.
        (*static_cast<void(***)(void*,std::uint8_t,std::uint32_t,float,std::uint32_t)>(component))[36](component,1,0,0.5f,6);
        return;
    }
}
REIMPL_REPLACE(0x1402f5000,leaf::Flash_Type_Command_Button_SU);

bool Update_Object_Key_Lists_SU(void* self,void* required,void* object,void* remove,void* add) {
    if(!required || !object) return false;
    bool changed=false;
    if(remove) { changed=Remove_Matching_Object_Keys_KN(self,object,remove); Remove_Named_Object_Effect(self,object,object,1); }
    if(add) { changed=static_cast<bool>(changed | Add_Weighted_Object_Key_SP(self,object,add)); Apply_Named_Object_Effect(self,object,object,1,1); }
    return changed;
}
REIMPL_REPLACE(0x14070c080,leaf::Update_Object_Key_Lists_SU);

void Validate_Detection_Ability_SU(void* object) {
    auto* ability=static_cast<Ability*>(object);
    Validate_Special_Ability_NT(object);
    char message[256]; // stack buffer +20..+120; next local is xmm6 at +120.
    if(0.0f>ability->Detection || ability->Detection>1.0f) {
        Format_Narrow_Unbounded_Flagged_IY(message,"Error: (%s) Detection_Chance is out of the allowable 0-1 range.",ability->Name.c_str());
        Log_Warn_Message_Popup(message,0,0); // rule 8: formatter's volatile r8/r9 are don't-care.
        const auto value=ability->Detection;
        ability->Detection=0.0f>value?0.0f:(1.0f<value?1.0f:value);
    }
    if(ability->Activation!=3) {
        // Signature from call site 1406f712c: rcx ability only; rax consumed as text pointer.
        const char* name=(*static_cast<const char*(***)(void*)>(object))[2](object);
        Format_Narrow_Unbounded_Flagged_IY(message,"Error: The only activation style supported for %s is Galactic_Automatic.",name);
        Log_Warn_Message_Popup(message,0,0);
        ability->Activation=3; ability->Flag=0;
    }
}
REIMPL_REPLACE(0x1406f70a0,leaf::Validate_Detection_Ability_SU);
}
