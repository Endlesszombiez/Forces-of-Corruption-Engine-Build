#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/story/queued_events.hpp"
#include "mode_vectors.hpp"
#include "game/foundation/memory.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_mn/leaf_api_mn.hpp"
#include "game/leaf/leaf_mo/leaf_api_mo.hpp"
#include "game/leaf/leaf_mw/leaf_api_mw.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "core/hook.hpp"
#include <windows.h>
namespace engine::modes {
namespace {
using Delete=void*(*)(void*,std::uint32_t);
struct Vector { const Delete* Table; void* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(sizeof(Vector)==0x18);
void Free_Vector(Vector& v,void(*deleteElements)(void*)) {
    if(!v.Data)return;
    if(v.Capacity&0x80000000u)HeapFree(GetProcessHeap(),0,v.Data);
    else if(deleteElements)deleteElements(v.Data);
    else foundation::Deallocate(v.Data);
    v.Data=nullptr;v.Count=0;v.Capacity&=0x80000000u;
}
void Delete_Objective_Elements(void* data){leaf::Delete_Text_Pairs_KO(data,3);}
void Delete_String_Elements(void* data){
    auto* cookie=static_cast<std::uint64_t*>(data)-1;
    auto* text=static_cast<game_stl::String*>(data)+*cookie;
    for(auto count=*cookie;count;--count)game_stl::Tidy(--text);
    foundation::Deallocate_Sized(cookie,*cookie*0x20+8);
}
void Destroy_Object_Pointers(void* self){Install_Vector_Table(self,Vector_Kind::Object_Pointers);Free_Vector(*static_cast<Vector*>(self),nullptr);}
void Destroy_Strings(void* self){Install_Vector_Table(self,Vector_Kind::Strings);Free_Vector(*static_cast<Vector*>(self),Delete_String_Elements);}
void* Delete_Vector_Array(void* self,std::uint32_t flags,void(*destroy)(void*)) {
    if(!(flags&2)) {destroy(self);if(flags&1)foundation::Deallocate_Sized(self,0x18);return self;}
    auto* cookie=static_cast<std::uint64_t*>(self)-1;
    auto* end=static_cast<Vector*>(self)+*cookie;
    for(auto count=*cookie;count;--count)destroy(--end);
    if(flags&1)foundation::Deallocate_Sized(cookie,*cookie*0x18+8);
    return cookie;
}
void* Delete_Scalar(void* self,std::uint32_t flags,void(*destroy)(void*)){
    destroy(self);if(flags&1)foundation::Deallocate_Sized(self,0x18);return self;
}
void* Delete_Positions(void* self,std::uint32_t flags){return Delete_Scalar(self,flags,Destroy_Positions);}
void* Delete_Delayed(void* self,std::uint32_t flags){
    Destroy_Delayed_Events(self);
    if(flags&1){foundation::retire_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(self),0x18);foundation::Deallocate_Sized(self,0x18);}
    return self;
}
void* Delete_Objectives(void* self,std::uint32_t flags){return Delete_Scalar(self,flags,Destroy_Objectives);}
void* Delete_Groups(void* self,std::uint32_t flags){return Delete_Scalar(self,flags,Destroy_Object_Groups);}
void* Delete_Bomber_States(void* self,std::uint32_t flags){return Delete_Scalar(self,flags,Destroy_Bomber_States);}
void* Delete_Player_Runs(void* self,std::uint32_t flags){return Delete_Scalar(self,flags,Destroy_Player_Runs);}
const Delete Tables[][1]={{leaf::Int_Vector_Delete_MN},{Delete_Positions},{Delete_Delayed},
    {Delete_Objectives},{Delete_Object_Pointers},{Delete_Groups},{leaf::String_DynamicVector_Delete_MW},
    {Delete_Bomber_States},{Delete_Player_Runs}};
}
void Install_Vector_Table(void* self,Vector_Kind kind) noexcept {static_cast<Vector*>(self)->Table=Tables[static_cast<unsigned>(kind)];}
void Destroy_Bomber_States(void* self){
    Install_Vector_Table(self,Vector_Kind::Bomber_States);
    Free_Vector(*static_cast<Vector*>(self),nullptr);
}
void Destroy_Player_Runs(void* self){
    Install_Vector_Table(self,Vector_Kind::Player_Runs);
    Free_Vector(*static_cast<Vector*>(self),[](void* elements){leaf::Delete_Bomber_States_PO(elements,3);});
}
REIMPL_REPLACE(0x1404924d0,Destroy_Bomber_States);
REIMPL_REPLACE(0x140492870,Delete_Bomber_States);
REIMPL_REPLACE(0x140492460,Destroy_Player_Runs);
REIMPL_REPLACE(0x140492830,Delete_Player_Runs);
void Destroy_Indices(void* self){Install_Vector_Table(self,Vector_Kind::Indices);Free_Vector(*static_cast<Vector*>(self),nullptr);}
REIMPL_REPLACE(0x14001e870,Destroy_Indices);
void Destroy_Positions(void* self){Install_Vector_Table(self,Vector_Kind::Positions);Free_Vector(*static_cast<Vector*>(self),nullptr);}
REIMPL_REPLACE(0x14019f060,Destroy_Positions);
REIMPL_REPLACE(0x14019f1c0,Delete_Positions);
void Destroy_Delayed_Events(void* self){engine::story::Clear(*static_cast<engine::story::Queue*>(self));Install_Vector_Table(self,Vector_Kind::Delayed_Events);}
REIMPL_REPLACE(0x140325dc0,Destroy_Delayed_Events);
REIMPL_REPLACE(0x140326340,Delete_Delayed);
void Destroy_Objectives(void* self){Install_Vector_Table(self,Vector_Kind::Objectives);Free_Vector(*static_cast<Vector*>(self),Delete_Objective_Elements);}
REIMPL_REPLACE(0x140325e30,Destroy_Objectives);
REIMPL_REPLACE(0x140326380,Delete_Objectives);
void* Delete_Object_Pointers(void* self,std::uint32_t flags){return Delete_Vector_Array(self,flags,Destroy_Object_Pointers);}

void Destroy_Object_Groups(void* self){Install_Vector_Table(self,Vector_Kind::Object_Groups);leaf::Destroy_Nested_String_Vector_OZ(self);}
REIMPL_REPLACE(0x14035b260,Delete_Groups);
}
namespace leaf {
void* GameObject_Vector_Deleting_Destroy_MO(void* self,std::uint32_t flags){return engine::modes::Delete_Object_Pointers(self,flags);}
REIMPL_REPLACE(0x14035b160,GameObject_Vector_Deleting_Destroy_MO);
void* Int_Vector_Delete_MN(void* self,std::uint32_t flags){return engine::modes::Delete_Vector_Array(self,flags,engine::modes::Destroy_Indices);}
REIMPL_REPLACE(0x140370030,Int_Vector_Delete_MN);
void* String_DynamicVector_Delete_MW(void* self,std::uint32_t flags){return engine::modes::Delete_Vector_Array(self,flags,engine::modes::Destroy_Strings);}
REIMPL_REPLACE(0x140326200,String_DynamicVector_Delete_MW);
std::uint32_t Destroy_Nested_String_Vector_OZ(void* self){
    // Generic nested-vector cleanup: use the first inner object's actual table,
    // including borrowed object-pointer vectors, strings and other instantiations.
    auto& v=*static_cast<engine::modes::Vector*>(self);
    if(!v.Data)return 0;
    if(v.Capacity&0x80000000u)HeapFree(GetProcessHeap(),0,v.Data);
    else {
        auto* cookie=static_cast<std::uint64_t*>(v.Data)-1;
        if(*cookie)(*static_cast<engine::modes::Delete**>(v.Data))[0](v.Data,3);
        else foundation::Deallocate_Sized(cookie,8);
    }
    v.Data=nullptr;v.Count=0;v.Capacity&=0x80000000u;return 0;
}
REIMPL_REPLACE(0x140326b80,Destroy_Nested_String_Vector_OZ);
void* Delete_Text_Pairs_KO(void* self,std::uint32_t flags){
    struct Pair{game_stl::String Narrow;game_stl::WString Wide;std::byte Tail[0x10];};
    static_assert(sizeof(Pair)==0x50);
    auto tidy=[](Pair* p){game_stl::Tidy(&p->Wide);game_stl::Tidy(&p->Narrow);};
    if(!(flags&2)){tidy(static_cast<Pair*>(self));if(flags&1)foundation::Deallocate_Sized(self,0x50);return self;}
    auto* cookie=static_cast<std::uint64_t*>(self)-1;
    auto* end=static_cast<Pair*>(self)+*cookie;
    for(auto count=*cookie;count;--count)tidy(--end);
    if(flags&1)foundation::Deallocate_Sized(cookie,*cookie*0x50+8);
    return cookie;
}
REIMPL_REPLACE(0x14001f520,Delete_Text_Pairs_KO);
}

namespace leaf {
void* Delete_Bomber_States_PO(void* self,std::uint32_t flags) {
    struct BomberState {
        std::uint8_t Gap[0x20];
        void* Owner;
        std::uint8_t Gap28[8];
        engine::modes::Vector Objects,Targets,States;
    };
    static_assert(sizeof(BomberState)==0x78 && offsetof(BomberState,States)==0x60);
    auto* state=static_cast<BomberState*>(self);
    auto destroy=[](BomberState* item){
        item->Owner=nullptr;
        engine::modes::Destroy_Bomber_States(&item->States);
        engine::modes::Delete_Object_Pointers(&item->Targets,0);
        engine::modes::Delete_Object_Pointers(&item->Objects,0);
    };
    if(!(flags&2)) {
        destroy(state);
        if(flags&1)foundation::Deallocate_Sized(state,sizeof(BomberState));
        return self;
    }
    auto* cookie=reinterpret_cast<std::uint64_t*>(state)-1;
    for(auto n=*cookie;n;--n)destroy(state+n-1);
    if(flags&1)foundation::Deallocate_Sized(cookie,*cookie*sizeof(BomberState)+8);
    return cookie;
}
REIMPL_REPLACE(0x140492670,leaf::Delete_Bomber_States_PO);
}
