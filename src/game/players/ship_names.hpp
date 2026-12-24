#pragma once
#include "game/render/ref_count.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/statics/msvc_stl.hpp"
namespace players::ship_names {
class Name_List final:public RefCountClass {
public:
    Name_List() noexcept;
    ~Name_List() override;
    static void* operator new(std::size_t size);
    static void operator delete(void* memory) noexcept;
    game_stl::String Filename;
    game_stl::Vector<game_stl::WString> Names{};
    std::uint64_t Cursor=0;
};
static_assert(sizeof(Name_List)==0x50 && offsetof(Name_List,Filename)==0x10 && offsetof(Name_List,Names)==0x30 && offsetof(Name_List,Cursor)==0x48);
struct Reference_Pair {void* Object;Name_List* Reference;};
struct Manager {void* Table;foundation::IdentityMap Map;game_stl::Vector<Reference_Pair> References;std::uint8_t Loaded;};
static_assert(sizeof(Manager)==0x68 && offsetof(Manager,Map)==8 && offsetof(Manager,References)==0x48 && offsetof(Manager,Loaded)==0x60);
Manager* Get();
Manager* Peek() noexcept;
void* Holder() noexcept;
void Reset_Holder() noexcept;
std::int32_t Initialize_Holder();
void* Delete_Holder(void*,std::uint32_t flags);
void Shutdown();
void* Construct(void* storage);
void* Delete_Manager(void*,std::uint32_t flags);
void* Delete_Name_List(void*,std::uint32_t flags);
bool Load_External_Names(void*);
void Reset_Cursors(void*);
// Borrowed process-wide output; later calls, including failures, may overwrite its text.
game_stl::WString* Next_Name(void* manager,const void* object_type);
std::uint8_t& Subtractive_Roman_Mode() noexcept;
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
namespace testing {void Fail_Next_Exit_Registration() noexcept; void Reset_Name_Output();}
#endif
}
namespace leaf_ei {void Clear_Dword_Pairs_For_Each_Entry(void*);}
