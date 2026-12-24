#pragma once
#include "graphics_detail.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/allocator.hpp"
#include "game/xml/document.hpp"
#include <map>
#include <memory>
#include <string_view>
#include <vector>
namespace engine::graphics {
// Containers retain the recovered release-MSVC prefix and aligned allocation
// convention for native owners and legacy hardware-capture call frames.
template<class T> struct Profile_Allocator {
 using value_type=T;using is_always_equal=std::true_type;
 Profile_Allocator()noexcept=default;template<class U>Profile_Allocator(const Profile_Allocator<U>&)noexcept{}
 T* allocate(std::size_t n){if(n>SIZE_MAX/sizeof(T))throw std::bad_array_new_length();return static_cast<T*>(game_stl::Allocate_Bytes(n*sizeof(T)));}
 void deallocate(T* p,std::size_t n)noexcept{game_stl::Deallocate_Bytes(p,n*sizeof(T));}
 template<class U>bool operator==(const Profile_Allocator<U>&)const noexcept{return true;}
};
struct Profile_Text:game_stl::String {
 Profile_Text()noexcept;explicit Profile_Text(std::string_view);
 Profile_Text(const Profile_Text&);Profile_Text(Profile_Text&&)noexcept;
 Profile_Text& operator=(const Profile_Text&);Profile_Text& operator=(Profile_Text&&)noexcept;
 ~Profile_Text();void Assign(std::string_view);void Swap(Profile_Text&)noexcept;
};
static_assert(sizeof(Profile_Text)==0x20);
template<class T>using Profile_Vector=std::vector<T,Profile_Allocator<T>>;
struct Hardware_Profile {
 Profile_Text Name;std::uint32_t Default_Detail=0,Padding24=0;
 Profile_Vector<Profile_Text> Names;
 double Texture_Megabytes=0,Cpu_GHz=0;
 std::uint32_t Pixel_Version=0,Vertex_Version=0;
 double Fill[4]{},Vertex_Rate=0;
 std::int32_t Vendor=-1;std::uint32_t Padding84=0;
 Profile_Vector<std::uint32_t> Devices;
};
static_assert(sizeof(Hardware_Profile)==0xa0&&offsetof(Hardware_Profile,Names)==0x28);
static_assert(offsetof(Hardware_Profile,Texture_Megabytes)==0x40&&offsetof(Hardware_Profile,Fill)==0x58&&offsetof(Hardware_Profile,Devices)==0x88);
struct Graphics_Profile_Entry {Graphics_Detail Detail;Profile_Text Name;};
static_assert(sizeof(Graphics_Profile_Entry)==0x50&&offsetof(Graphics_Profile_Entry,Name)==0x30);
struct Hardware_Configuration {Profile_Text Name;Hardware_Profile Profile;};
static_assert(sizeof(Hardware_Configuration)==0xc0);
using Graphics_Profile_Map=std::map<std::uint32_t,Graphics_Detail,std::less<std::uint32_t>,foundation::Allocator<std::pair<const std::uint32_t,Graphics_Detail>>>;
struct Graphics_Profile_Database {
 std::uint8_t Loaded=0;std::byte Padding01[3]{};std::uint32_t Index=0;
 std::uint64_t Timestamp=0;Profile_Text Filename;
 Graphics_Profile_Map Details;Profile_Vector<Hardware_Profile> Hardware;
 Hardware_Profile* Selected=nullptr;Hardware_Profile Captured;
 static void* operator new(std::size_t);static void operator delete(void*)noexcept;
 void Clear();void Clear_Hardware();void Release_Hardware();
};
static_assert(offsetof(Graphics_Profile_Database,Filename)==0x10&&offsetof(Graphics_Profile_Database,Details)==0x30);
struct Graphics_Property {const char* Name;std::uint32_t Type,Padding;std::uintptr_t Offset,Auxiliary;};
struct Graphics_Property_Index {std::uint32_t Hash,Index;};
static_assert(sizeof(Graphics_Property)==32&&sizeof(Graphics_Property_Index)==8);
const Graphics_Property* Graphics_Properties(bool hardware)noexcept;
Graphics_Property_Index* Build_Graphics_Property_Index(bool hardware);
Graphics_Profile_Database& Graphics_Profiles();
Graphics_Profile_Database* Existing_Graphics_Profiles()noexcept;
void Destroy_Graphics_Profiles()noexcept;
Hardware_Profile* Selected_Hardware_Profile()noexcept;
const Hardware_Profile& Captured_Hardware_Profile();
void Reset_Graphics_Detail(Graphics_Detail&)noexcept;
bool Assign_Graphics_Detail_Property(Graphics_Detail&,std::string_view,std::string_view);
bool Assign_Hardware_Property(Hardware_Configuration&,std::string_view,std::string_view,bool replace=false);
void Parse_Graphics_Profile(Graphics_Profile_Database&,Graphics_Profile_Entry&,engine_xml::Document&,std::uint8_t* known_screens=nullptr);
void Parse_Hardware_Configuration(Hardware_Configuration&,engine_xml::Document&);
Hardware_Profile Copy_Hardware_Profile(const void*);
void Append_Hardware_Profile(Graphics_Profile_Database&,const void*);
bool Match_Hardware_Profile(Graphics_Profile_Database&,const void*);
bool Find_Graphics_Profile(const Graphics_Profile_Database&,std::uint32_t,Graphics_Detail&)noexcept;
bool Selected_Graphics_Profile(const Graphics_Profile_Database&,std::uint32_t,Graphics_Detail&)noexcept;
bool Load_Graphics_Profiles(Graphics_Profile_Database&,const game_stl::String&,bool only_newer);
}
