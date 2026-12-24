#include "game/ui/battle_summary.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/render/draw_primitive_registry.hpp"
#include "game/statics/record104_storage.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/statics/static_templates.hpp"
#include "game/modes/manager.hpp"
#include "game/signals/list_resources.hpp"
#include "game/events/queue.hpp"
#include "game/text/text_record.hpp"
#include "game/render/shader_quality.hpp"
#include "game/render/graphics_detail.hpp"
#include "game/render/terrain_spline.hpp"
#include "game/render/model_access.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/listbox.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_sj/leaf_api_sj.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jr/leaf_api_jr.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// Original element names unknown; the insertions copy exactly these words.
struct Words16 { std::uint32_t Values[4]; };
static_assert(sizeof(Words16)==16);static_assert(offsetof(Words16,Values)==0);
struct Record104 { std::uint8_t Storage[104]; };
static_assert(sizeof(Record104)==104);
std::uint64_t Grow_SW(std::uint64_t capacity,std::uint64_t requested,std::uint64_t maximum,bool saturate) {
    if(capacity>maximum-(capacity>>1)) {
        if(saturate) return maximum;
        leaf::Throw_Bad_Array_New_Length_Entry();
    }
    const auto result=(std::max)(requested,capacity+(capacity>>1));
    if(result>maximum) leaf::Throw_Bad_Array_New_Length_Entry();
    return result;
}
}
namespace leaf {
void* Insert_Dword_SW(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<std::uint32_t>*>(self); auto* pos=static_cast<std::uint32_t*>(position);
    const auto count=v->size();
    if(count==0x3fffffffffffffff) Throw_Container_Length_RX();
    const auto capacity=Grow_SW(v->capacity(),count+1,0x3fffffffffffffff,false);
    const auto index=pos-v->First;
    auto* data=static_cast<std::uint32_t*>(game_stl::Allocate_Bytes(capacity*4)); auto* result=data+index;
    *result=*static_cast<const std::uint32_t*>(value);
    if(pos==v->Last) std::memmove(data,v->First,reinterpret_cast<std::uintptr_t>(v->Last)-reinterpret_cast<std::uintptr_t>(v->First));
    else {
        std::memmove(data,v->First,reinterpret_cast<std::uintptr_t>(pos)-reinterpret_cast<std::uintptr_t>(v->First));
        std::memmove(result+1,pos,reinterpret_cast<std::uintptr_t>(v->Last)-reinterpret_cast<std::uintptr_t>(pos));
    }
    if(v->First) game_stl::Deallocate_Bytes(v->First,v->capacity()*4);
    v->First=data; v->Last=data+count+1; v->End=data+capacity; return result;
}
REIMPL_REPLACE(0x1402c2bf0,leaf::Insert_Dword_SW);
void Reset_Qword_Capacity_SW(void* self,std::uint64_t requested) {
    auto* v=static_cast<game_stl::Vector<std::uint64_t>*>(self);
    if(requested>0x1fffffffffffffff) Throw_Container_Length_RX();
    const auto capacity=Grow_SW(v->capacity(),requested,0x1fffffffffffffff,true);
    if(v->First) { game_stl::Deallocate_Bytes(v->First,v->capacity()*8); v->First=nullptr;v->Last=nullptr;v->End=nullptr; }
    auto* data=static_cast<std::uint64_t*>(Allocate_Count_Qwords_IY(self,capacity));
    v->First=data;v->Last=data;v->End=data+capacity;
}
REIMPL_REPLACE(0x140378eb0,leaf::Reset_Qword_Capacity_SW);
void* Concatenate_Strings_SW(void* result,const void* left,const void* right) {
    auto* out=static_cast<game_stl::String*>(result);const auto* a=static_cast<const game_stl::String*>(left);const auto* b=static_cast<const game_stl::String*>(right);
    const auto na=a->Size,nb=b->Size;
    constexpr std::uint64_t maximum=0x7fffffffffffffff;
    if(nb>maximum-na) Throw_Vector_Too_Long_RW();
    const char* pa=a->c_str();const char* pb=b->c_str();const auto size=na+nb;
    out->Pointer=nullptr;out->Size=0;out->Capacity=0;
    std::uint64_t capacity=15;char* data=out->Buffer;
    if(size>15) { capacity=(std::min)(size|15,maximum);capacity=(std::max)(capacity,std::uint64_t{22}); data=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1));out->Pointer=data; }
    out->Size=size;out->Capacity=capacity;
    std::memmove(data,pa,na);std::memmove(data+na,pb,nb);data[size]=0;return result;
}
REIMPL_REPLACE(0x14046a6c0,leaf::Concatenate_Strings_SW);
void* Replace_String_Range_SW(void* self,std::uint64_t position,std::uint64_t erased,const void* source,std::uint64_t length) {
    auto* s=static_cast<game_stl::String*>(self);const auto size=s->Size;
    if(position>size) { reimpl::original<void(*)()>(0x1400501e0)();return nullptr; }
    const auto available=size-position;erased=(std::min)(available,erased);
    auto* text=static_cast<const char*>(source);
    if(erased==length) std::memmove(const_cast<char*>(s->c_str())+position,text,length);
    else if(length<erased) {
        s->Size=size-erased+length;auto* at=const_cast<char*>(s->c_str())+position;
        std::memmove(at,text,length);std::memmove(at+length,at+erased,available-erased+1);
    } else {
        const auto added=length-erased;
        if(s->Capacity-size<added) return Reallocate_String_Replacement_SQ(self,added,0,position,erased,text,length);
        s->Size=size+added;auto* data=const_cast<char*>(s->c_str());auto* at=data+position;auto* tail=at+erased;
        auto prefix=length;
        const auto address=reinterpret_cast<std::uintptr_t>(text);
        if(reinterpret_cast<std::uintptr_t>(at)<address+length && address<=reinterpret_cast<std::uintptr_t>(data)+size) prefix=address<reinterpret_cast<std::uintptr_t>(tail)?reinterpret_cast<std::uintptr_t>(tail)-address:0;
        std::memmove(tail+added,tail,available-erased+1);std::memmove(at,text,prefix);std::memmove(at+prefix,text+prefix+added,length-prefix);
    }
    return self;
}
REIMPL_REPLACE(0x140092a00,leaf::Replace_String_Range_SW);
void Resize_Record80_SW(void* self,std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<leaf_f::Record50>*>(self);const auto size=v->size();auto* last=v->Last;
    if(count<size) { auto* end=v->First+count;for(auto* p=end;p!=last;++p) engine::ui::Destroy_Listbox_Column(p);v->Last=end; }
    else if(size<count) {
        if(v->capacity()<count) { Grow_Records80_SK(self,count);return; }
        for(auto n=count-size;n;--n,++last) engine::ui::Construct_Listbox_Column(last);
        v->Last=last;
    }
}
REIMPL_REPLACE(0x140126ed0,leaf::Resize_Record80_SW);
}

#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/core/debug.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include <intrin.h>
namespace {
// Original names unknown. Fields and strides below come from the assigned
// routines' loads/stores; virtual objects retain the game's vtable pointer.
template<class Fn> Fn Slot_SW(void* object,std::size_t index) { return reinterpret_cast<Fn>((*static_cast<void***>(object))[index]); }
struct Vec3 { float X,Y,Z; };
static_assert(sizeof(Vec3)==12);
static_assert(offsetof(Vec3,X)==0);static_assert(offsetof(Vec3,Y)==4);static_assert(offsetof(Vec3,Z)==8);
struct Matrix { float Rows[3][4]; };
static_assert(sizeof(Matrix)==48);static_assert(offsetof(Matrix,Rows)==0);
struct Opaque144 { void** Vtable;std::uint8_t Rest[136]; };
static_assert(sizeof(Opaque144)==144);
struct IdPointer { std::int32_t Id;std::uint32_t Padding;void* Pointer; };
static_assert(offsetof(IdPointer,Id)==0);static_assert(offsetof(IdPointer,Pointer)==8);static_assert(sizeof(IdPointer)==16);
#pragma pack(push,4)
struct Record48 { std::uint32_t Zero;std::uint64_t A,B,C;std::uint32_t D;std::uint8_t Flag;std::uint8_t Padding[7];std::uint64_t E; };
#pragma pack(pop)
static_assert(offsetof(Record48,Zero)==0);static_assert(offsetof(Record48,A)==4);static_assert(offsetof(Record48,B)==12);static_assert(offsetof(Record48,C)==20);static_assert(offsetof(Record48,D)==28);static_assert(offsetof(Record48,Flag)==32);static_assert(offsetof(Record48,E)==40);static_assert(sizeof(Record48)==48);
struct TypeLink { void* Unknown;TypeLink* Next; };
static_assert(offsetof(TypeLink,Next)==8);
struct CacheOwner {
    game_stl::Vector<IdPointer> Ids;
    game_stl::Vector<Record48> Records;
    std::uint8_t Pad_30[0x8];
    std::uint32_t Generation;
    std::uint32_t Cursor;
    std::uint32_t IdCount;
    std::uint32_t RecordCount;
    std::uint32_t Used;
};
static_assert(offsetof(CacheOwner,Ids)==0x0);
static_assert(offsetof(CacheOwner,Records)==0x18);
static_assert(offsetof(CacheOwner,Generation)==0x38);
static_assert(offsetof(CacheOwner,Cursor)==0x3c);
static_assert(offsetof(CacheOwner,IdCount)==0x40);
static_assert(offsetof(CacheOwner,RecordCount)==0x44);
static_assert(offsetof(CacheOwner,Used)==0x48);
struct Shape {
    std::uint32_t Words[15];
    std::uint8_t FlagA;
    std::uint8_t FlagB;
    std::uint8_t Pad_3e[0x2];
    std::uint32_t TailWords[5];
};
static_assert(offsetof(Shape,Words)==0x0);
static_assert(offsetof(Shape,FlagA)==0x3c);
static_assert(offsetof(Shape,FlagB)==0x3d);
static_assert(offsetof(Shape,TailWords)==0x40);
static_assert(sizeof(Shape)==0x54);
struct ShapeOwner {
    game_stl::Vector<Shape>* Groups;
};
static_assert(offsetof(ShapeOwner,Groups)==0x0);
struct MemberObject {
    void** Vtable;
    void** ReferenceVtable;
};
static_assert(offsetof(MemberObject,Vtable)==0x0);
static_assert(offsetof(MemberObject,ReferenceVtable)==0x8);
struct NamedItem {
    std::uint8_t Pad_0[0x62];
    std::uint8_t Selected;
    std::uint8_t Pad_63[0x5];
    void* Key;
};
static_assert(offsetof(NamedItem,Selected)==0x62);
static_assert(offsetof(NamedItem,Key)==0x68);
struct SelectionOwner {
    game_stl::Vector<NamedItem*> Items;
    std::uint8_t Pad_18[0x18];
    std::int32_t SelectedIndex;
};
static_assert(offsetof(SelectionOwner,Items)==0x0);
static_assert(offsetof(SelectionOwner,SelectedIndex)==0x30);
struct Membership {
    std::uint8_t Pad_0[0x8];
    void* Next;
    void* Following;
    std::uint8_t Pad_18[0x8];
    void* Owner;
};
static_assert(offsetof(Membership,Next)==0x8);
static_assert(offsetof(Membership,Following)==0x10);
static_assert(offsetof(Membership,Owner)==0x20);
struct MembershipObject {
    std::uint8_t Pad_0[0x8];
    Membership* Memberships;
};
static_assert(offsetof(MembershipObject,Memberships)==0x8);
struct NameIndexOwner {
    std::uint8_t Pad_0[0x48];
    void* Object;
    std::uint8_t Pad_50[0x34];
    std::int32_t Index;
};
static_assert(offsetof(NameIndexOwner,Object)==0x48);
static_assert(offsetof(NameIndexOwner,Index)==0x84);
struct ScaleType {
    game_stl::String Name;
    std::uint8_t Pad_20[0x388];
    float Duration;
};
static_assert(offsetof(ScaleType,Name)==0x0);
static_assert(offsetof(ScaleType,Duration)==0x3a8);
struct ScaleOwner {
    std::uint8_t Pad_0[0x80];
    ScaleType* Type;
    std::uint8_t Pad_88[0x1b8];
    std::uint32_t Elapsed;
    float Duration;
    std::uint8_t Pad_248[0x28];
    std::uint8_t Flags;
};
static_assert(offsetof(ScaleOwner,Type)==0x80);
static_assert(offsetof(ScaleOwner,Elapsed)==0x240);
static_assert(offsetof(ScaleOwner,Duration)==0x244);
static_assert(offsetof(ScaleOwner,Flags)==0x270);
struct Widget {
    std::uint8_t Pad_0[0xa8];
    std::uint32_t Id;
};
static_assert(offsetof(Widget,Id)==0xa8);
struct RegistryHolder {
    std::uint8_t Pad_0[0x18];
    void* Registry;
};
static_assert(offsetof(RegistryHolder,Registry)==0x18);
struct DeleteItem {
    void** Vtable;
    std::uint8_t Pad_8[0x60];
    std::uint8_t Retain;
};
static_assert(offsetof(DeleteItem,Vtable)==0x0);
static_assert(offsetof(DeleteItem,Retain)==0x68);
struct IdOwner {
    std::uint8_t Pad_0[0x4c];
    std::int32_t Id;
};
static_assert(offsetof(IdOwner,Id)==0x4c);
struct DeleteOwner {
    std::uint8_t Pad_0[0x28];
    IdOwner* Source;
    std::uint8_t Pad_30[0x8];
    DeleteItem** First;
    DeleteItem** Last;
};
static_assert(offsetof(DeleteOwner,Source)==0x28);
static_assert(offsetof(DeleteOwner,First)==0x38);
static_assert(offsetof(DeleteOwner,Last)==0x40);
struct RegistryRecord {
    std::uint8_t Pad_0[0x30];
    std::int32_t State;
};
static_assert(offsetof(RegistryRecord,State)==0x30);
struct SplineNode {
    std::uint8_t Pad_0[0x8];
    SplineNode* Next;
    std::uint8_t Pad_10[0x8];
    void* Member;
};
static_assert(offsetof(SplineNode,Next)==0x8);
static_assert(offsetof(SplineNode,Member)==0x18);
struct SplineList {
    std::uint8_t Pad_0[0x180];
    SplineNode* First;
    std::uint8_t Pad_188[0x18];
    std::uint32_t Count;
    std::uint8_t Pad_1a4[0x4];
    std::int32_t CachedIndex;
    std::uint8_t Pad_1ac[0x4];
    SplineNode* CachedNode;
};
static_assert(offsetof(SplineList,First)==0x180);
static_assert(offsetof(SplineList,Count)==0x1a0);
static_assert(offsetof(SplineList,CachedIndex)==0x1a8);
static_assert(offsetof(SplineList,CachedNode)==0x1b0);
struct SplineOwner {
    std::uint8_t Pad_0[0x8];
    SplineList* List;
};
static_assert(offsetof(SplineOwner,List)==0x8);
struct DrawItem {
    void** Vtable;
    std::uint8_t Pad_8[0x8];
    std::uint8_t Member[16];
    std::int32_t Count;
    std::uint8_t Remove;
};
static_assert(offsetof(DrawItem,Vtable)==0x0);
static_assert(offsetof(DrawItem,Member)==0x10);
static_assert(offsetof(DrawItem,Count)==0x20);
static_assert(offsetof(DrawItem,Remove)==0x24);
struct TextSource {
    std::uint8_t Pad_0[0xc];
    std::uint32_t Id;
};
static_assert(offsetof(TextSource,Id)==0xc);
#pragma pack(push,4)
struct TextOwner {
    void* First;
    void* Second;
    std::uint32_t Count;
    std::uint32_t Id;
    TextSource* Source;
    game_stl::WString Text;
    std::uint8_t FlagA;
    std::uint8_t FlagB;
    std::uint8_t FlagC;
    std::uint8_t Pad_43[0x1];
    std::uint64_t State;
    std::uint32_t Mode;
};
#pragma pack(pop)
static_assert(offsetof(TextOwner,First)==0x0);
static_assert(offsetof(TextOwner,Second)==0x8);
static_assert(offsetof(TextOwner,Count)==0x10);
static_assert(offsetof(TextOwner,Id)==0x14);
static_assert(offsetof(TextOwner,Source)==0x18);
static_assert(offsetof(TextOwner,Text)==0x20);
static_assert(offsetof(TextOwner,FlagA)==0x40);
static_assert(offsetof(TextOwner,FlagB)==0x41);
static_assert(offsetof(TextOwner,FlagC)==0x42);
static_assert(offsetof(TextOwner,State)==0x44);
static_assert(offsetof(TextOwner,Mode)==0x4c);

} // namespace
namespace leaf {
void Resize_Texture_Rects_SW(void* self,std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<Opaque144>*>(self);const auto size=v->size();auto* last=v->Last;
    if(count<size) {
        auto* end=v->First+count;
        // TextureRectClass deleting destructor, slot 0; signature from call
        // site 0x1401d20c9: rcx element, edx=0; result ignored.
        for(auto* p=end;p!=last;++p) Slot_SW<void*(*)(void*,std::uint32_t)>(p,0)(p,0);
        v->Last=end;
    } else if(size<count) {
        if(v->capacity()<count) { Grow_TextureRects_SL(self,count);return; }
        for(auto n=count-size;n;--n,++last) Construct_TextureRectClass(last);
        v->Last=last;
    }
}
REIMPL_REPLACE(0x1401d2060,leaf::Resize_Texture_Rects_SW);
void Resize_Cache_Tables_SW(void* self,std::uint32_t ids,std::uint32_t records) {
    if(!ids || !records) return;
    auto* owner=static_cast<CacheOwner*>(self);++owner->Generation;owner->Used=0;owner->Cursor=0;
    auto& a=owner->Ids;auto size=a.size();auto* last=a.Last;
    if(ids<size) a.Last=a.First+ids;
    else if(size<ids) {
        if(a.capacity()<ids) Grow_Id_Pointers_SK(&a,ids);
        else { for(auto n=ids-size;n;--n,++last) { last->Id=-1;last->Pointer=nullptr; }a.Last=last; }
    }
    auto& b=owner->Records;size=b.size();auto* end=b.Last;
    if(records<size) b.Last=b.First+records;
    else if(size<records) {
        if(b.capacity()<records) Grow_Records48_SJ(&b,records);
        else { for(auto n=records-size;n;--n,++end) {end->Zero=0;end->A=0;end->B=0;end->C=0;end->D=0;end->Flag=0;end->E=0;}b.Last=end; }
    }
    owner->IdCount=ids;owner->RecordCount=records;
}
REIMPL_REPLACE(0x14059ebb0,leaf::Resize_Cache_Tables_SW);
std::uintptr_t Append_Grouped_Shape_SW(void* self,const void* value) {
    auto* owner=static_cast<ShapeOwner*>(self);const auto* src=static_cast<const Shape*>(value);
    auto* v=owner->Groups+static_cast<std::int32_t>(src->Words[0]);auto* dst=v->Last;
    if(dst==v->End) return reinterpret_cast<std::uintptr_t>(Insert_Shape_SJ(v,dst,value));
    for(int i=0;i<15;++i) dst->Words[i]=src->Words[i];dst->FlagA=src->FlagA;dst->FlagB=src->FlagB;
    const auto first=src->TailWords[0];++v->Last;dst->TailWords[0]=first;
    for(int i=1;i<5;++i) dst->TailWords[i]=src->TailWords[i];
    return src->TailWords[4];
}
REIMPL_REPLACE(0x140356410,leaf::Append_Grouped_Shape_SW);
std::uintptr_t Append_Interface_Reference_SW(void* self,const void* value) {
    auto* v=static_cast<game_stl::Vector<MemberObject*>*>(self);auto* last=v->Last;
    if(last==v->End) return reinterpret_cast<std::uintptr_t>(Insert_Interface_Reference_SR(self,last,value));
    auto* object=*static_cast<MemberObject* const*>(value);*last=object;std::uintptr_t result=0;
    if(object) {
        // signature from call site 0x14051fa09: rcx=reference subobject,
        // rdx=destination slot and r8=source slot are still defined.
        auto fn=reinterpret_cast<std::uintptr_t(*)(void*,void*,const void*)>(object->ReferenceVtable[0]);
        result=fn(&object->ReferenceVtable,last,value);
    }
    ++v->Last;return result;
}
REIMPL_REPLACE(0x14051f9e0,leaf::Append_Interface_Reference_SW);
void Select_Named_Item_SW(void* self,std::uintptr_t pass_rdx,void* source,void* key) {
    if(!source && !key) return;auto* owner=static_cast<SelectionOwner*>(self);
    auto* registry=*engine::modes::Manager_Field<void*,0x38>();auto mode=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(registry) {
        // signature from call site 0x14029250d: rcx global receiver;
        // rdx/r8/r9 retain this function's three entry arguments.
        mode=Slot_SW<std::int32_t(*)(void*,std::uintptr_t,void*,void*)>(registry,28)(registry,pass_rdx,source,key);
    }
    if(mode) return;if(!key) key=Find_Owner_Named_Element_RV(source);if(!key) return;
    auto* first=owner->Items.First;const auto count=static_cast<std::int32_t>(owner->Items.size());
    for(std::int32_t i=0;i<count;++i) if(first[i]->Key && first[i]->Key==key) {owner->SelectedIndex=i;first[i]->Selected=1;return;}
}
REIMPL_REPLACE(0x1402924d0,leaf::Select_Named_Item_SW);
void Detach_Typed_Memberships_SW(std::uintptr_t /*unused*/,void* object) {
    engine::signals::Detach_Typed_Memberships(0,object);
}
REIMPL_REPLACE(0x140220ef0,leaf::Detach_Typed_Memberships_SW);
void Set_Typed_Name_Index_SW(void* self,const char* name) {
    auto* owner=static_cast<NameIndexOwner*>(self);void* object=owner->Object;bool found=false;
    if(object) {
        // signature from call site 0x140265f44: rcx receiver and untouched
        // rdx=name; rax is the returned type chain.
        auto* type=Slot_SW<TypeLink*(*)(void*,const char*)>(object,4)(object,name);
        for(;type;type=type->Next) if(type==engine::graphics::Hierarchy_Type<TypeLink>()) {found=true;break;}
    }
    owner->Index=(found && name)?Find_Owner_String_Index_RW(object,name):0;
}
REIMPL_REPLACE(0x140265f20,leaf::Set_Typed_Name_Index_SW);
void Activate_Scale_Up_SW(void* self) {
    auto* owner=static_cast<ScaleOwner*>(self);auto* type=owner->Type;const auto duration=type?type->Duration:0.0f;
    owner->Duration=duration;
    if(duration!=0.0f) {owner->Flags|=0x10;owner->Elapsed=0;return;}
    const char* name=(type && type->Name.Size)?type->Name.c_str():nullptr;
    Debug_Printf("Warning!  Tried to activate scale up on component %s which doesn't have duration specified\012",name);
}
REIMPL_REPLACE(0x140350df0,leaf::Activate_Scale_Up_SW);
void Dispatch_Fleet_Widget_SW(void* first,void* second) {
    const auto id=static_cast<Widget*>(second)->Id;
    // The recovered target is void; this callback has no direct callers.
    if(id-0x32fu<=9 || id-0x2cbu<=19) Swap_Fleet_Widgets_SO(engine::ui::Command_Bar_At<void,0x140b27f60>(),first,second);
}
REIMPL_REPLACE(0x140347a40,leaf::Dispatch_Fleet_Widget_SW);
extern "C" void* Owned_Named_Method_140347a40() noexcept {return reinterpret_cast<void*>(&leaf::Dispatch_Fleet_Widget_SW);}
void Reset_Motion_Transition_Thunk_SW(void* self,float duration,float blend) { Reset_Motion_Transition_SS(self,duration,blend); }
REIMPL_REPLACE(0x1402cb770,leaf::Reset_Motion_Transition_Thunk_SW);
void Remove_Inactive_Child_SW(void* self,void* object,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    auto* owner=static_cast<DeleteOwner*>(self);
    // signature from call site 0x1404af9c6: rcx=rdx=object; r8/r9 entry
    // parameters remain untouched. eax is tested.
    if(!Slot_SW<std::int32_t(*)(void*,void*,std::uintptr_t,std::uintptr_t)>(object,28)(object,object,pass_r8,pass_r9)) return;
    auto** p=owner->First;if(p==owner->Last) return;
    while(Find_Global_Child_SF(*p)!=object) {++p;if(p==owner->Last) return;}
    if(p==owner->Last || (*p)->Retain || *engine::modes::Manager_Field<std::int32_t,0x18>()==3) return;
    auto* record=static_cast<RegistryRecord*>(Record72_At_Index_Entry((*engine::modes::Manager_Field<RegistryHolder*,0x38>())->Registry,owner->Source->Id));
    if(record->State) return;
    // signature from call sites 0x1404afa4b and 0x1404afa5e:
    // rcx=item (slot 2, ignored result), then rcx=item, edx=1 (slot 0).
    Slot_SW<void(*)(void*)>(*p,2)(*p);
    auto* item=*p;if(item) Slot_SW<void*(*)(void*,std::uint32_t)>(item,0)(item,1);
    std::memmove(p,p+1,reinterpret_cast<std::uintptr_t>(owner->Last)-reinterpret_cast<std::uintptr_t>(p+1));--owner->Last;
}
REIMPL_REPLACE(0x1404af9b0,leaf::Remove_Inactive_Child_SW);
void Fill_Spline_List_SW(void* self,std::uintptr_t unused,const std::uint32_t* triple) {
    auto* owner=static_cast<SplineOwner*>(self);const auto count=owner->List->Count;
    for(std::uint32_t i=0;i<count;++i) {
        auto* list=owner->List;const auto index=static_cast<std::int32_t>(i);
        if(i==static_cast<std::uint32_t>(list->CachedIndex)+1) {++list->CachedIndex;list->CachedNode=list->CachedNode->Next;}
        else if(index!=list->CachedIndex) {
            list->CachedNode=list->First;list->CachedIndex=0;
            for(std::int32_t j=0;j<index;++j) {list->CachedNode=list->CachedNode->Next;++list->CachedIndex;}
        }
        void* member=list->CachedNode->Member;auto* item=member?static_cast<std::uint8_t*>(member)-offsetof(DrawItem,Member):nullptr;
        if(!reinterpret_cast<const engine::graphics::Terrain_Spline*>(item)->Height_Mode) Fill_Spline_Draw_Buffers_SO(item,unused,triple);
    }
}
REIMPL_REPLACE(0x140190ca0,leaf::Fill_Spline_List_SW);
void* Construct_Text_Record_SW(void* self,const void* text,void* source,std::uint8_t flag_a,std::uint8_t flag_b,std::uint32_t mode) {
    return engine::text::Construct_Text_Record(self,text,source,flag_a,flag_b,mode);
}
REIMPL_REPLACE(0x14026cd80,leaf::Construct_Text_Record_SW);
void Queue_Completed_Pair_Event_SW() {
    if(!engine::ui::Battle_End().Continue_Vote || !*reimpl::at<std::uint8_t>(0x140a61d24)) return;
    const auto count=reimpl::original<std::int32_t(*)(void*,std::int32_t,std::int32_t)>(0x140490750)(engine::ui::Battle_Result_Votes(),2,0);
    if(count!=Count_Flagged62_And_180(::players::Primary_Field<void>())) return;
    auto* event=game_stl::Game_New(0x50);if(event) event=reimpl::original<void*(*)(void*)>(0x1404adfd0)(event);
    ::tiny::Set_Byte_Field<0x48>(event,0);Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
    ::tiny::Store_Byte_Field<0x44, 0x0>(engine::ui::Battle_Result_Votes());
}
REIMPL_REPLACE(0x14008c270,leaf::Queue_Completed_Pair_Event_SW);
}

#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
namespace {
struct HitState {
    std::uint8_t Pad_0[0x8];
    float X;
    float Y;
    std::uint8_t Pad_10[0x4];
    float Width;
    float Height;
    std::uint8_t Pad_1c[0x14];
    float Scale;
};
static_assert(offsetof(HitState,X)==0x8);
static_assert(offsetof(HitState,Y)==0xc);
static_assert(offsetof(HitState,Width)==0x14);
static_assert(offsetof(HitState,Height)==0x18);
static_assert(offsetof(HitState,Scale)==0x30);
struct HitType {
    std::uint8_t Pad_0[0x2c9];
    std::uint8_t Enabled;
};
static_assert(offsetof(HitType,Enabled)==0x2c9);
struct HitObject {
    std::uint8_t Pad_0[0xb8];
    HitType* Type;
};
static_assert(offsetof(HitObject,Type)==0xb8);
struct HitEntry {
    HitObject* Object;
    std::uint8_t Pad_8[0x130];
    void* Widget;
    std::uint8_t Tail[0x48];
};
static_assert(offsetof(HitEntry,Object)==0x0);
static_assert(offsetof(HitEntry,Widget)==0x138);
static_assert(sizeof(HitEntry)==0x188);
struct UIOwner {
    std::uint8_t Pad_0[0xde0];
    HitEntry* Entries;
    std::int32_t Count;
    std::uint8_t Pad_dec[0x1d4];
    void* Camera;
    std::uint8_t Pad_fc8[0x30];
    float Width;
    float Height;
    std::uint8_t Pad_1000[0x8];
    float ScaleX;
    float ScaleY;
    std::uint8_t Pad_1010[0x110c];
    std::int32_t Hide;
    std::uint8_t Pad_2120[0xc];
    float PixelX;
    float PixelY;
};
static_assert(offsetof(UIOwner,Entries)==0xde0);
static_assert(offsetof(UIOwner,Count)==0xde8);
static_assert(offsetof(UIOwner,Camera)==0xfc0);
static_assert(offsetof(UIOwner,Width)==0xff8);
static_assert(offsetof(UIOwner,Height)==0xffc);
static_assert(offsetof(UIOwner,ScaleX)==0x1008);
static_assert(offsetof(UIOwner,ScaleY)==0x100c);
static_assert(offsetof(UIOwner,Hide)==0x211c);
static_assert(offsetof(UIOwner,PixelX)==0x212c);
static_assert(offsetof(UIOwner,PixelY)==0x2130);
struct OrbitKey {
    Vec3 Absolute;
    std::uint8_t Pad_c[0xc];
    Vec3 Offset;
    std::int32_t Start;
    std::int32_t Mode;
    std::int32_t ObjectId;
    std::uint8_t Pad_30[0x14];
    float Rise;
    float Fall;
    std::int32_t Period;
    std::uint8_t Reverse;
    std::uint8_t TranslationOnly;
    std::uint8_t Tail[0x2];
};
static_assert(offsetof(OrbitKey,Absolute)==0x0);
static_assert(offsetof(OrbitKey,Offset)==0x18);
static_assert(offsetof(OrbitKey,Start)==0x24);
static_assert(offsetof(OrbitKey,Mode)==0x28);
static_assert(offsetof(OrbitKey,ObjectId)==0x2c);
static_assert(offsetof(OrbitKey,Rise)==0x44);
static_assert(offsetof(OrbitKey,Fall)==0x48);
static_assert(offsetof(OrbitKey,Period)==0x4c);
static_assert(offsetof(OrbitKey,Reverse)==0x50);
static_assert(offsetof(OrbitKey,TranslationOnly)==0x51);
static_assert(sizeof(OrbitKey)==0x54);
struct OrbitType {
    std::uint8_t Pad_0[0x4dc];
    float HeightOffset;
};
static_assert(offsetof(OrbitType,HeightOffset)==0x4dc);
struct OrbitObject {
    std::uint8_t Pad_0[0x78];
    Vec3 Position;
    std::uint8_t Pad_84[0x214];
    OrbitType* Type;
    void* Model;
    std::uint8_t Pad_2a8[0x9b];
    std::uint8_t State;
};
static_assert(offsetof(OrbitObject,Position)==0x78);
static_assert(offsetof(OrbitObject,Type)==0x298);
static_assert(offsetof(OrbitObject,Model)==0x2a0);
static_assert(offsetof(OrbitObject,State)==0x343);
struct OrbitOwner {
    std::uint8_t Pad_0[0x8];
    OrbitKey* Keys;
    std::int32_t Count;
    std::uint8_t Pad_14[0xcc];
    Matrix Transform;
    std::uint8_t Pad_110[0x30];
    std::uint8_t Enabled;
    std::uint8_t Pad_141[0x3];
    float HeightOffset;
    std::uint8_t Pad_148[0x18];
    RegistryHolder* Registry;
};
static_assert(offsetof(OrbitOwner,Keys)==0x8);
static_assert(offsetof(OrbitOwner,Count)==0x10);
static_assert(offsetof(OrbitOwner,Transform)==0xe0);
static_assert(offsetof(OrbitOwner,Enabled)==0x140);
static_assert(offsetof(OrbitOwner,HeightOffset)==0x144);
static_assert(offsetof(OrbitOwner,Registry)==0x160);
struct LightFrame {
    std::uint8_t Pad_0[0x60];
    Vec3 Direction0;
    Vec3 Ambient;
    float Intensity0;
    float Intensity1;
    float Intensity2;
    Vec3 Color0;
    Vec3 Color1;
    Vec3 Color2;
    std::uint8_t Pad_a8[0x18];
    Vec3 UnusedDirection0;
    Vec3 Direction1;
    Vec3 Direction2;
    float Near;
    float Far;
    Vec3 FogColor;
    std::uint8_t FogEnabled;
    std::uint8_t Pad_f9[0x3];
    float FogBlend;
    std::uint8_t Pad_100[0x10];
    Vec3 ExtraColor;
    std::uint8_t Pad_11c[0x20];
    Vec3 Tint;
    std::uint8_t Tail[0x50];
};
static_assert(offsetof(LightFrame,Direction0)==0x60);
static_assert(offsetof(LightFrame,Ambient)==0x6c);
static_assert(offsetof(LightFrame,Intensity0)==0x78);
static_assert(offsetof(LightFrame,Intensity1)==0x7c);
static_assert(offsetof(LightFrame,Intensity2)==0x80);
static_assert(offsetof(LightFrame,Color0)==0x84);
static_assert(offsetof(LightFrame,Color1)==0x90);
static_assert(offsetof(LightFrame,Color2)==0x9c);
static_assert(offsetof(LightFrame,UnusedDirection0)==0xc0);
static_assert(offsetof(LightFrame,Direction1)==0xcc);
static_assert(offsetof(LightFrame,Direction2)==0xd8);
static_assert(offsetof(LightFrame,Near)==0xe4);
static_assert(offsetof(LightFrame,Far)==0xe8);
static_assert(offsetof(LightFrame,FogColor)==0xec);
static_assert(offsetof(LightFrame,FogEnabled)==0xf8);
static_assert(offsetof(LightFrame,FogBlend)==0xfc);
static_assert(offsetof(LightFrame,ExtraColor)==0x110);
static_assert(offsetof(LightFrame,Tint)==0x13c);
static_assert(sizeof(LightFrame)==0x198);
struct LightTarget {
    std::uint8_t Pad_0[0x10];
    Vec3 Ambient;
    float Intensity0;
    float Intensity1;
    float Intensity2;
    Vec3 Color0;
    Vec3 Color1;
    Vec3 Color2;
    Vec3 Direction0;
    Vec3 Zero1;
    Vec3 Zero2;
    Vec3 UnusedDirection0;
    Vec3 Direction1;
    Vec3 Direction2;
    float SH[27];
};
static_assert(offsetof(LightTarget,Ambient)==0x10);
static_assert(offsetof(LightTarget,Intensity0)==0x1c);
static_assert(offsetof(LightTarget,Intensity1)==0x20);
static_assert(offsetof(LightTarget,Intensity2)==0x24);
static_assert(offsetof(LightTarget,Color0)==0x28);
static_assert(offsetof(LightTarget,Color1)==0x34);
static_assert(offsetof(LightTarget,Color2)==0x40);
static_assert(offsetof(LightTarget,Direction0)==0x4c);
static_assert(offsetof(LightTarget,Zero1)==0x58);
static_assert(offsetof(LightTarget,Zero2)==0x64);
static_assert(offsetof(LightTarget,UnusedDirection0)==0x70);
static_assert(offsetof(LightTarget,Direction1)==0x7c);
static_assert(offsetof(LightTarget,Direction2)==0x88);
static_assert(offsetof(LightTarget,SH)==0x94);
struct LightObject {
    std::uint8_t Pad_0[0x1e4];
    Vec3 ExtraColor;
    std::uint8_t Pad_1f0[0x20];
    float Tint[4];
    std::uint8_t Pad_220[0x60];
    LightTarget* Target;
};
static_assert(offsetof(LightObject,ExtraColor)==0x1e4);
static_assert(offsetof(LightObject,Tint)==0x210);
static_assert(offsetof(LightObject,Target)==0x280);
struct LightOwner {
    std::uint8_t Pad_0[0x78];
    std::uint8_t AnimatedFog;
    std::uint8_t Pad_79[0x7];
    LightObject* Object;
    std::uint8_t Pad_88[0x8];
    LightFrame* Frames;
    std::uint8_t Pad_98[0x8];
    std::int32_t Index;
    std::uint8_t Pad_a4[0x4];
    float Near;
    float Far;
    Vec3 FogColor;
    std::uint8_t FogEnabled;
    std::uint8_t UseFog;
    std::uint8_t Pad_be[0x2];
    float SH[27];
    Vec3 AmbientOffset;
};
static_assert(offsetof(LightOwner,AnimatedFog)==0x78);
static_assert(offsetof(LightOwner,Object)==0x80);
static_assert(offsetof(LightOwner,Frames)==0x90);
static_assert(offsetof(LightOwner,Index)==0xa0);
static_assert(offsetof(LightOwner,Near)==0xa8);
static_assert(offsetof(LightOwner,Far)==0xac);
static_assert(offsetof(LightOwner,FogColor)==0xb0);
static_assert(offsetof(LightOwner,FogEnabled)==0xbc);
static_assert(offsetof(LightOwner,UseFog)==0xbd);
static_assert(offsetof(LightOwner,SH)==0xc0);
static_assert(offsetof(LightOwner,AmbientOffset)==0x12c);

void Identity_SW(Matrix& matrix,const Vec3& position) {
    matrix.Rows[0][0]=1;matrix.Rows[0][1]=0;matrix.Rows[0][2]=0;matrix.Rows[0][3]=position.X;
    matrix.Rows[1][0]=0;matrix.Rows[1][1]=1;matrix.Rows[1][2]=0;matrix.Rows[1][3]=position.Y;
    matrix.Rows[2][0]=0;matrix.Rows[2][1]=0;matrix.Rows[2][2]=1;matrix.Rows[2][3]=position.Z;
}
}
namespace leaf {
void* Insert_Record104_SW(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<Record104>*>(self);auto* pos=static_cast<Record104*>(position);
    const auto index=pos-v->First;const auto count=v->size();
    if(count==0x276276276276276) Throw_Container_Length_RX();
    const auto capacity=Grow_SW(v->capacity(),count+1,0x276276276276276,true);
    auto* data=static_cast<Record104*>(statics::Allocate_Record104_Storage(self,capacity));auto* result=data+index;
    // FH4 try-state 0: IP map 0x140986b47 covers 0x14040b427..519.
    // Catch funclet 0x1407e3ff0 frees the allocation and rethrows; the
    // element copy is trivial and the range unwind actions are empty.
    try {
        Copy_Record_64_JR(result,value);auto* end=v->Last;auto* dst=data;
        if(pos==end) {for(auto* src=v->First;src!=end;++src,++dst) Copy_Record_64_JR(dst,src);}
        else {
            for(auto* src=v->First;src!=pos;++src,++dst) Copy_Record_64_JR(dst,src);
            end=v->Last;dst=result+1;for(auto* src=pos;src!=end;++src,++dst) Copy_Record_64_JR(dst,src);
        }
    } catch(...) {
        statics::Deallocate_Record104_Storage(self,data,capacity);throw;
    }
    statics::Adopt_Record104_Storage(self,data,count+1,capacity);return result;
}
REIMPL_REPLACE(0x14040b350,leaf::Insert_Record104_SW);
void* Pick_Fleet_Widget_SW(void* self,const float* pixel) {
    auto* owner=static_cast<UIOwner*>(self);float origin[4];float direction[4];
    Camera_Pixel_Ray_RY(owner->Camera,_mm_cvttss_si32(_mm_set_ss(pixel[0])),_mm_cvttss_si32(_mm_set_ss(pixel[1])),origin,direction);
    for(std::int32_t i=0;i<owner->Count;++i) {
        auto* entry=owner->Entries+i;auto* type=entry->Object->Type;
        if(!type || !type->Enabled) continue;
        // signature from call site 0x1403cd534: only rcx widget is defined;
        // rax points to the returned rectangle and scale record (slot 76).
        auto* state=Slot_SW<HitState*(*)(void*)>(entry->Widget,76)(entry->Widget);
        if(state->Width==0.0f || state->Height==0.0f) continue;
        const float halfx=(state->Width/2.0f)*state->Scale;
        if(state->X-halfx>origin[0] || origin[0]>halfx+state->X) continue;
        const float halfy=(state->Height/2.0f)*state->Scale;
        if(state->Y-halfy>origin[1] || origin[1]>halfy+state->Y) continue;
        return owner->Entries[i].Widget;
    }
    return nullptr;
}
REIMPL_REPLACE(0x1403cd4a0,leaf::Pick_Fleet_Widget_SW);
std::uintptr_t Position_Fleet_Hint_SW(void* self) {
    auto* owner=static_cast<UIOwner*>(self);auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x339));if(!widget) return 0;
    if(owner->Hide==1) {
        // signature from call site 0x1403ddf14: rcx widget, dl=1, r8
        // loaded vtable. The call's rax is returned unchanged (slot 15).
        auto* table=*static_cast<void***>(widget);
        return Slot_SW<std::uintptr_t(*)(void*,std::uint8_t,void*)>(widget,15)(widget,1,table);
    }
    float origin[4],direction[4];Camera_Pixel_Ray_RY(owner->Camera,_mm_cvttss_si32(_mm_set_ss(owner->PixelX)),_mm_cvttss_si32(_mm_set_ss(owner->PixelY)),origin,direction);
    float size[2];
    // signature from call site 0x1403ddf5d: rcx widget, rdx points to
    // two floats in caller home space; result otherwise unused (slot 85).
    Slot_SW<void(*)(void*,float*)>(widget,85)(widget,size);
    Vec3 position{size[0]/2.0f+20.0f+origin[0],origin[1]-(size[1]/2.0f+20.0f),0};
    if(size[0]/2.0f+position.X>owner->Width) position.X=position.X-(40.0f+size[0]);
    if(size[1]/2.0f+position.Y>owner->Height) position.Y=position.Y+(40.0f+size[1]);
    float screen[2]={0,0};Project_World_Point_BW(owner->Camera,&position,&screen[0],&screen[1],nullptr);
    screen[0]*=owner->ScaleX;screen[1]*=owner->ScaleY;return Set_Component_Position_OQ(widget,screen,nullptr,1);
}
REIMPL_REPLACE(0x1403ddee0,leaf::Position_Fleet_Hint_SW);
void Flush_Spline_Draw_List_SW() {
    if(!static_cast<std::int32_t>(engine::graphics::Draw_Primitive_Vertex_Total())) return;
    const std::uint32_t identity[12]={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0};
    Set_Matrix_And_Enable_SQ(identity);std::uint64_t first;Add_Int_To_Indexed_Entry_And_Lock(static_cast<std::int32_t>(engine::graphics::Draw_Primitive_Vertex_Total()),&first);
    auto* node=reinterpret_cast<SplineNode*>(engine::graphics::Draw_Primitive_Registry().Sentinel.RingNext);auto* sentinel=reinterpret_cast<SplineNode*>(&engine::graphics::Draw_Primitive_Registry().Sentinel);std::uint32_t offset=0;
    while(node!=sentinel) {
        void* member=node->Member;auto* item=member?reinterpret_cast<DrawItem*>(static_cast<std::uint8_t*>(member)-offsetof(DrawItem,Member)):nullptr;
        const auto length=item->Count;
        if(length>0) {
            // signature from call site 0x1401955ac: rcx item, rdx output,
            // r8=vtable (loaded to dispatch slot 6); result ignored.
            Slot_SW<void(*)(void*,void*,void*)>(item,6)(item,reinterpret_cast<void*>(first+static_cast<std::int64_t>(static_cast<std::int32_t>(offset))*24),item->Vtable);
            offset+=static_cast<std::uint32_t>(length);
        }
        if(!item->Remove) node=node->Next;
        else {
            member=node->Member;item=member?reinterpret_cast<DrawItem*>(static_cast<std::uint8_t*>(member)-offsetof(DrawItem,Member)):nullptr;
            if(item) {
                node=node->Next;
                if(Detach_Intrusive_Membership_BP(&engine::graphics::Draw_Primitive_Registry(),item->Member)) {
                    // signature from call site 0x1401955eb: rcx item only,
                    // slot 1 release; result ignored.
                    Slot_SW<void(*)(void*)>(item,1)(item);
                }
            }
        }
    }
    reimpl::original<void(*)(std::int32_t,void*,std::uint8_t,std::uint8_t)>(0x14013d400)(0,nullptr,0,0);
    Bump_Slot_B_Then_Tail_14017fc70(0,0,0,0);
}
REIMPL_REPLACE(0x1401954f0,leaf::Flush_Spline_Draw_List_SW);
bool Sample_Orbit_Endpoint_SW(void* self,std::int32_t index,std::int32_t frame,float* output) {
    auto* owner=static_cast<OrbitOwner*>(self);output[0]=0;output[1]=0;output[2]=0;
    if(index>=owner->Count || (index!=0 && index!=owner->Count-1)) return false;
    auto* key=owner->Keys+index;if(key->Mode!=3 || frame<=key->Start) return false;
    bool resolved=false;
    if(key->ObjectId==-1) {output[0]=key->Absolute.X;output[1]=key->Absolute.Y;output[2]=key->Absolute.Z;resolved=true;}
    else {
        auto* object=static_cast<OrbitObject*>(collision::Find_Object_By_Id(owner->Registry->Registry,static_cast<std::uint32_t>(key->ObjectId)));
        if(object) {
            void* model=object->Model;
            if(model) {
                if(statics::Field_If_Attached_Or_Minus_One<0xc4>(static_cast<const std::uint8_t*>(model))==0x1b) {
                    Vec3 pos;reimpl::original<void*(*)(void*,void*)>(0x140264c70)(model,&pos);
                    output[2]=pos.Z+key->Offset.Z;output[1]=pos.Y+key->Offset.Y;output[0]=pos.X+key->Offset.X;
                    Identity_SW(owner->Transform,pos);owner->HeightOffset=0;
                } else {
                    auto fn=Slot_SW<Matrix*(*)(void*,std::uintptr_t)>(model,7);
                    // signature from call sites 0x14049ca08/aa3: rcx model,
                    // rdx is the loaded slot-7 function address; rax matrix.
                    auto* transform=fn(model,reinterpret_cast<std::uintptr_t>(fn));
                    if(key->TranslationOnly) {
                        output[0]=transform->Rows[0][3];output[1]=transform->Rows[1][3];output[2]=transform->Rows[2][3];
                        Identity_SW(owner->Transform,Vec3{output[0],output[1],output[2]});
                        output[0]=output[0]+key->Offset.X;output[2]=key->Offset.Z+output[2];output[1]=key->Offset.Y+output[1];
                    } else {
                        reimpl::original<void(*)(void*,void*,void*)>(0x1404ab900)(transform,&key->Offset,output);
                        // signature from call site 0x14049cabb: rcx model;
                        // no other argument register defined since prior call.
                        transform=Slot_SW<Matrix*(*)(void*)>(model,7)(model);
                        for(int r=0;r<3;++r) for(int c=0;c<4;++c) owner->Transform.Rows[r][c]=transform->Rows[r][c];
                    }
                    output[2]=object->Type->HeightOffset+output[2];owner->HeightOffset=object->Type->HeightOffset;
                }
                owner->Enabled=1;resolved=true;
            } else if(object->State!=0xff) {
                output[2]=object->Position.Z+key->Offset.Z;output[1]=object->Position.Y+key->Offset.Y;output[0]=key->Offset.X+object->Position.X;resolved=true;
            }
        }
        if(!resolved) resolved=reimpl::original<bool(*)(const void*,const void*,void*,bool)>(0x14049bc30)(self,key,output,true);
    }
    if(!resolved) return false;
    Vec3 anchor;Sample_Anchor_Position_SQ(self,&anchor,frame);
    const float z=output[2]-anchor.Z,y=output[1]-anchor.Y,x=output[0]-anchor.X;
    const auto elapsed=static_cast<std::int32_t>(static_cast<std::uint32_t>(frame)-static_cast<std::uint32_t>(key->Start));
    float ramp=Integrated_Ramp_CA(reinterpret_cast<std::uintptr_t>(self),static_cast<float>(elapsed%key->Period)/static_cast<float>(key->Period),key->Rise,key->Fall);
    float angle=(ramp<0.0f?0.0f:(ramp>1.0f?1.0f:ramp))*360.0f;if(key->Reverse) angle=360.0f-angle;
    Matrix rotation;Identity_SW(rotation,Vec3{0,0,0});
    // .rdata 0x1408007dc (pi), 0x1408007d4 (2), 0x1408007f4 (360).
    const float radians=((3.1415927410125732f*2.0f)/360.0f)*angle;Rotate_Matrix_Z_BP(&rotation,radians);
    output[0]=(((rotation.Rows[0][0]*x+rotation.Rows[0][1]*y)+rotation.Rows[0][2]*z)+rotation.Rows[0][3])+anchor.X;
    output[1]=(((rotation.Rows[1][0]*x+rotation.Rows[1][1]*y)+rotation.Rows[1][2]*z)+rotation.Rows[1][3])+anchor.Y;
    output[2]=(((rotation.Rows[2][0]*x+rotation.Rows[2][1]*y)+rotation.Rows[2][2]*z)+rotation.Rows[2][3])+anchor.Z;
    return true;
}
REIMPL_REPLACE(0x14049c810,leaf::Sample_Orbit_Endpoint_SW);
void Apply_Animated_Lighting_SW(void* self) {
    auto* owner=static_cast<LightOwner*>(self);auto* target=owner->Object->Target;
    target->Ambient=owner->Frames[owner->Index].Ambient;
    auto* frame=owner->Frames+owner->Index;
    const auto intensity0=frame->Intensity0;target->UnusedDirection0=frame->UnusedDirection0;target->Color0=frame->Color0;target->Direction0=frame->Direction0;target->Intensity0=intensity0;
    frame=owner->Frames+owner->Index;const auto intensity1=frame->Intensity1;target->Direction1=frame->Direction1;target->Color1=frame->Color1;target->Zero1=Vec3{0,0,0};target->Intensity1=intensity1;
    frame=owner->Frames+owner->Index;const auto intensity2=frame->Intensity2;target->Direction2=frame->Direction2;target->Color2=frame->Color2;target->Zero2=Vec3{0,0,0};target->Intensity2=intensity2;
    Zero_Object_6c_Entry(target->SH);Vec3_Add_Scaled_Unit_Entry(target->SH,&target->Ambient.X);
    Accumulate_SH_Irradiance_CH(target->SH,&target->Direction1.X,&target->Color1.X,target->Intensity1);
    Accumulate_SH_Irradiance_CH(target->SH,&target->Direction2.X,&target->Color2.X,target->Intensity2);
    Apply_Animation_Jitter_KX(self,target);Add_SH_Coefficients_KX(target->SH,owner->SH);
    if(engine::graphics::Shader_Quality()==0) {target->Ambient.X+=owner->AmbientOffset.X;target->Ambient.Y=owner->AmbientOffset.Y+target->Ambient.Y;target->Ambient.Z=owner->AmbientOffset.Z+target->Ambient.Z;}
    if(!owner->UseFog) tiny::Set_Byte_Field<0x74>(self,0);
    else if(!owner->AnimatedFog) {
        tiny::Set_Byte_Field<0x74>(self,owner->FogEnabled);
        statics::Set_Three_Ints<0x68>(static_cast<std::uint8_t*>(self),reinterpret_cast<const std::uint32_t*>(&owner->FogColor));Set_Float_Pair_RX(self,owner->Near,owner->Far);
    } else {
        tiny::Set_Byte_Field<0x74>(self,owner->Frames[owner->Index].FogEnabled);
        statics::Set_Three_Ints<0x68>(static_cast<std::uint8_t*>(self),reinterpret_cast<const std::uint32_t*>(&owner->Frames[owner->Index].FogColor));
        frame=owner->Frames+owner->Index;
        // xmm2 is explicitly loaded with Far and passed through to the setter.
        const float far_value=frame->Far,blend=frame->FogBlend;
        Set_Float_Pair_RX(self,(1.0f-blend)*frame->Near+(far_value-0.00009999999747378752f)*blend,far_value);
    }
    if(engine::graphics::Reduced_Graphics()) tiny::Set_Byte_Field<0x74>(self,0);
    frame=owner->Frames+owner->Index;auto* object=owner->Object;float color[4]={object->Tint[0],frame->Tint.X,frame->Tint.Y,frame->Tint.Z};
    for(int i=0;i<4;++i) object->Tint[i]=color[i];
    owner->Object->ExtraColor=owner->Frames[owner->Index].ExtraColor;
    tiny::Do_Nothing(); // Verified empty native temporary destructor1401a20b0.
}
REIMPL_REPLACE(0x140277830,leaf::Apply_Animated_Lighting_SW);
}
