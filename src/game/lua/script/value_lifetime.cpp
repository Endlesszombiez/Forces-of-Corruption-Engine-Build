#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/render/ref_count.hpp"
#include "game/statics/msvc_stl.hpp"
namespace {
struct Type_Record {std::uint64_t Unused;const void* Parent;};
struct Header {const void* Vtable;std::uint32_t References,Padding;};
struct Table {Header Base;game_stl::Vector<RefCountClass*> Values;};
static_assert(sizeof(Header)==0x10 && sizeof(Table)==0x28);
std::uint32_t Add(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::AddRef();}
std::uint32_t Release(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::Release();}
void Destroy_Number(void* p){if(p)engine::lua::Delete_Number_Value(p,1);}
const void* Number_Record(void*){return engine::lua::Number_Type();}
int Number_Tag(void*){return 4;}
void Destroy_Bool(void* p){if(p)engine::lua::Delete_Bool_Value(p,1);}
void Destroy_Table(void* p){if(p)engine::lua::Delete_Table_Value(p,1);}
const void* Bool_Record(void*){return engine::lua::Bool_Type();}
const void* Table_Record(void*){return engine::lua::Table_Type();}
int Bool_Tag(void*){return 5;}
int Table_Tag(void*){return 2;}
struct Vtable {std::uint32_t(*Add)(void*);std::uint32_t(*Release)(void*);void*(*Delete)(void*,std::uint32_t);void(*Destroy)(void*);const void*(*Type)(void*);int(*Tag)(void*);};
static_assert(sizeof(Vtable)==0x30);
Vtable number_table{Add,Release,engine::lua::Delete_Number_Value,Destroy_Number,Number_Record,Number_Tag};
Vtable bool_table{Add,Release,engine::lua::Delete_Bool_Value,Destroy_Bool,Bool_Record,Bool_Tag};
Vtable array_table{Add,Release,engine::lua::Delete_Table_Value,Destroy_Table,Table_Record,Table_Tag};
template<int Tag> const void* Pointer_Record(void*) {
 if constexpr(Tag==3)return engine::lua::Pointer_Type();
 if constexpr(Tag==7)return engine::lua::Function_Int_Type();
 if constexpr(Tag==8)return engine::lua::Function_Type();
 if constexpr(Tag==10)return engine::lua::Void_Pointer_Type();
}
template<int Tag> int Pointer_Tag(void*){return Tag;}
template<int Tag> const Vtable& Pointer_Table(){static const Vtable table{Add,Release,engine::lua::Delete_Number_Value,Destroy_Number,Pointer_Record<Tag>,Pointer_Tag<Tag>};return table;}
void Base_Header(void* p){RefCountClass base;static_cast<Header*>(p)->Vtable=*reinterpret_cast<void**>(&base);}
}
const void* engine::lua::Pointer_Type() noexcept{static const Type_Record type{0,Root_Type()};return &type;}
const void* engine::lua::Function_Int_Type() noexcept{static const Type_Record type{0,Root_Type()};return &type;}
const void* engine::lua::Function_Type() noexcept{static const Type_Record type{0,Root_Type()};return &type;}
const void* engine::lua::Void_Pointer_Type() noexcept{static const Type_Record type{0,Root_Type()};return &type;}
void engine::lua::Initialize_Pointer_Header(void* p,Pointer_Kind kind) noexcept{
 auto* h=static_cast<Header*>(p);
 switch(kind){
 case Pointer_Kind::Pointer:h->Vtable=&Pointer_Table<3>();break;
 case Pointer_Kind::Function_Int:h->Vtable=&Pointer_Table<7>();break;
 case Pointer_Kind::Function:h->Vtable=&Pointer_Table<8>();break;
 case Pointer_Kind::Void_Pointer:h->Vtable=&Pointer_Table<10>();break;
 }
 h->References=0;
}
const void* engine::lua::Bool_Type() noexcept{static const Type_Record type{0,Root_Type()};return &type;}
const void* engine::lua::Table_Type() noexcept{static const Type_Record type{0,Root_Type()};return &type;}
void engine::lua::Initialize_Bool_Header(void* p) noexcept{auto* h=static_cast<Header*>(p);h->Vtable=&bool_table;h->References=0;}
void engine::lua::Initialize_Table_Header(void* p) noexcept{auto* h=static_cast<Header*>(p);h->Vtable=&array_table;h->References=0;}
void* engine::lua::Delete_Bool_Value(void* p,std::uint32_t flags){Base_Header(p);if(flags&1)game_stl::Game_Delete(p,0x18);return p;}
void* engine::lua::Delete_Table_Value(void* p,std::uint32_t flags){
    auto& v=static_cast<Table*>(p)->Values;
    auto** end=v.Last;
    for(auto** at=v.First;at!=end;++at)if(*at)(*at)->Release();
    if(v.First)game_stl::Deallocate_Bytes(v.First,static_cast<std::uint64_t>(v.End-v.First)*sizeof(void*));
    v={};Base_Header(p);if(flags&1)game_stl::Game_Delete(p,0x28);return p;
}

const void* engine::lua::Number_Type() noexcept{static const Type_Record type{0,Root_Type()};return &type;}
void engine::lua::Initialize_Number_Header(void* p) noexcept{auto* h=static_cast<Header*>(p);h->Vtable=&number_table;h->References=0;}
void* engine::lua::Delete_Number_Value(void* p,std::uint32_t flags){Base_Header(p);if(flags&1)game_stl::Game_Delete(p,0x18);return p;}
