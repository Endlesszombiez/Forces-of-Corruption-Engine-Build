#include "graphics_profiles.hpp"
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_api.hpp"
#include <algorithm>
#include <bit>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
#include <utility>
namespace engine::graphics {
namespace {
constexpr Graphics_Property detail_properties[]={
 {"ScreenResolutionWidth",6,0,0x24,0},{"ScreenResolutionHeight",6,0,0x28,0},{"ScreenAALevel",6,0,0x2c,0},
 {"TextureMipLevel",6,0,0,0},{"ShaderDetailLevel",6,0,4,0},{"WaterDetailLevel",6,0,8,0},{"ShadowDetail",6,0,0x1c,0},
 {"ShadowVolumes",0,0,0xc,0},{"SoftShadows",0,0,0xd,0},{"HeatDistortions",0,0,0xe,0},{"Bloom",0,0,0xf,0},
 {"DynamicLighting",0,0,0x10,0},{"ParticleDetail",8,0,0x14,0},{"MeshDetail",8,0,0x18,0},{"EnvironmentDetail",8,0,0x20,0}};
constexpr Graphics_Property hardware_properties[]={
 {"DefaultGraphicDetailLevel",5,0,0x40,0},{"GraphicDetailSettingName",0x1b,0,0x48,0},
 {"CPUSpeed",10,0,0x68,0},{"TextureMemory",10,0,0x60,0},
 {"PixelShaderVersionHEX",12,0,0x70,0},{"VertexShaderVersionHEX",12,0,0x74,0},
 {"VendorIDHEX",13,0,0xa0,0},{"DeviceIDListHEX",0x1a,0,0xa8,0},
 {"FillRateMpsPS13",10,0,0x80,0},{"FillRateMpsPS14",10,0,0x88,0},
 {"FillRateMpsPS20",10,0,0x90,0},{"VertexRateMvsVS11",10,0,0x98,0}};
std::unique_ptr<Graphics_Profile_Database>& Owner(){static std::unique_ptr<Graphics_Profile_Database> owner;return owner;}
std::string Upper(std::string_view in,bool bounded=true){std::string out(in);if(!bounded||out.size()<1024){out.resize(std::strlen(out.c_str()));for(char& c:out)if(c>='a'&&c<='z')c=char(c+'A'-'a');}return out;}
std::uint32_t Hash(std::string_view in){if(in.size()>UINT32_MAX)throw std::length_error("Graphics profile name");return leaf::crc32_bytes_Entry(in.data(),std::uint32_t(in.size()),0);}
std::string Node_Name(const engine_xml::Node& node){for(int i=0;i<node.Attributes.ActiveCount;++i)if(std::strcmp(node.Attributes.Vector[i].Key,"name")==0)return Upper(node.Attributes.Vector[i].Value);return {};}
template<class F>void Walk(const engine_xml::Node& root,F visit){for(auto* n=&root;;){visit(*n);if(n->Children.ActiveCount){n=n->Children.Vector[0];continue;}while(n!=&root&&n->SiblingIndex+1>=n->Parent->Children.ActiveCount)n=n->Parent;if(n==&root)return;n=n->Parent->Children.Vector[n->SiblingIndex+1];}}
std::int32_t Integer(const char* s){static_assert(sizeof(long)==4);return static_cast<std::int32_t>(std::strtol(s,nullptr,10));}
std::uint32_t Hex(const char* s){std::uint32_t n=0;std::sscanf(s,"%x",&n);return n;}
template<class F>void Tokens(std::string_view text,F visit){if(text.size()>=8192)return;std::string in(text);std::size_t begin=0;while((begin=in.find_first_not_of(" ,\t\n\r",begin))!=std::string::npos){auto end=in.find_first_of(" ,\t\n\r",begin);visit(in.substr(begin,end-begin));if(end==std::string::npos)return;begin=end;}}
// A read-only view accepts both owned records and the recovered capture frame.
struct Hardware_View {
 game_stl::String Name;std::uint32_t Default_Detail,Padding24;
 game_stl::Vector<game_stl::String> Names;double Texture_Megabytes,Cpu_GHz;
 std::uint32_t Pixel_Version,Vertex_Version;double Fill[4],Vertex_Rate;
 std::int32_t Vendor;std::uint32_t Padding84;game_stl::Vector<std::uint32_t> Devices;
};
static_assert(sizeof(Hardware_View)==sizeof(Hardware_Profile));
}
Profile_Text::Profile_Text()noexcept{Buffer[0]=0;Size=0;Capacity=15;}
Profile_Text::Profile_Text(std::string_view s):Profile_Text(){Assign(s);}
Profile_Text::Profile_Text(const Profile_Text& s):Profile_Text({s.c_str(),std::size_t(s.Size)}){}
Profile_Text::Profile_Text(Profile_Text&& s)noexcept:Profile_Text(){Swap(s);}
Profile_Text& Profile_Text::operator=(const Profile_Text& s){if(this!=&s)Assign({s.c_str(),std::size_t(s.Size)});return *this;}
Profile_Text& Profile_Text::operator=(Profile_Text&& s)noexcept{if(this!=&s){game_stl::Tidy(this);Swap(s);}return *this;}
Profile_Text::~Profile_Text(){game_stl::Tidy(this);}
void Profile_Text::Swap(Profile_Text& s)noexcept{std::swap(static_cast<game_stl::String&>(*this),static_cast<game_stl::String&>(s));}
void Profile_Text::Assign(std::string_view s){if(s.size()==SIZE_MAX)throw std::length_error("Graphics profile text");Profile_Text fresh;fresh.Size=s.size();if(s.size()>15){fresh.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(s.size()+1));fresh.Capacity=s.size();}char* p=fresh.Capacity>15?fresh.Pointer:fresh.Buffer;if(s.size())std::memcpy(p,s.data(),s.size());p[s.size()]=0;Swap(fresh);}
void* Graphics_Profile_Database::operator new(std::size_t n){return foundation::Allocate(n);}void Graphics_Profile_Database::operator delete(void* p)noexcept{foundation::Deallocate(p);}
void Graphics_Profile_Database::Clear_Hardware(){Selected=nullptr;Hardware.clear();}
void Graphics_Profile_Database::Release_Hardware(){Clear_Hardware();Profile_Vector<Hardware_Profile>().swap(Hardware);}
void Graphics_Profile_Database::Clear(){Details.clear();Clear_Hardware();Loaded=0;}
Graphics_Profile_Database& Graphics_Profiles(){auto& p=Owner();if(!p)p.reset(new Graphics_Profile_Database);return *p;}
Graphics_Profile_Database* Existing_Graphics_Profiles()noexcept{return Owner().get();}
void Destroy_Graphics_Profiles()noexcept{Owner().reset();}
Hardware_Profile* Selected_Hardware_Profile()noexcept{auto* p=Existing_Graphics_Profiles();return p?p->Selected:nullptr;}
const Hardware_Profile& Captured_Hardware_Profile(){return Graphics_Profiles().Captured;}
const Graphics_Property* Graphics_Properties(bool hardware)noexcept{return hardware?hardware_properties:detail_properties;}
Graphics_Property_Index* Build_Graphics_Property_Index(bool hardware){const auto count=hardware?12u:15u;auto* result=static_cast<Graphics_Property_Index*>(foundation::Allocate(count*sizeof(Graphics_Property_Index)));try{for(unsigned i=0;i<count;++i)result[i]={Hash(Upper(Graphics_Properties(hardware)[i].Name,false)),i};std::sort(result,result+count,[](const auto& a,const auto& b){return a.Hash<b.Hash;});return result;}catch(...){foundation::Deallocate(result);throw;}}
void Reset_Graphics_Detail(Graphics_Detail& d)noexcept{
 // Original reset preserves screen choices. Clear owned padding deterministically.
 d.Texture=0;d.Shader=3;d.Water=2;d.Shadow_Volumes=false;d.Soft_Shadows=false;d.Heat=false;d.Bloom=false;
 d.Dynamic_Lighting=0;d.Particles=0;d.Mesh=0;d.Shadow_Detail=0;d.Environment=0;
}
bool Assign_Graphics_Detail_Property(Graphics_Detail& out,std::string_view name,std::string_view value){
 if(name.empty())return false;if(value.empty())return true;const auto key=Upper(name,false);const std::string text(value);
 for(const auto& p:detail_properties)if(key==Upper(p.Name,false)){
  auto* at=reinterpret_cast<std::byte*>(&out)+p.Offset;
  if(p.Type==6){const auto n=Integer(text.c_str());std::memcpy(at,&n,4);}
  else if(p.Type==8){const float n=float(std::strtod(text.c_str(),nullptr));std::memcpy(at,&n,4);}
  else{const bool n=(text.size()==1&&text[0]=='1')||text[0]=='Y'||text[0]=='y'||text[0]=='T'||text[0]=='t';std::memcpy(at,&n,1);}
  return true;
 }return false;
}
bool Assign_Hardware_Property(Hardware_Configuration& out,std::string_view name,std::string_view value,bool replace){
 if(name.empty())return false;if(value.empty())return true;const auto key=Upper(name,false);const std::string text(value);
 for(const auto& p:hardware_properties)if(key==Upper(p.Name,false)){
  auto* at=reinterpret_cast<std::byte*>(&out)+p.Offset;
  if(p.Type==5){const auto n=Integer(text.c_str());std::memcpy(at,&n,4);}
  else if(p.Type==10){const double n=std::strtod(text.c_str(),nullptr);std::memcpy(at,&n,8);}
  else if(p.Type==12||p.Type==13){const auto n=Hex(text.c_str());std::memcpy(at,&n,4);}
  else if(p.Type==0x1b){if(replace)out.Profile.Names.clear();Tokens(value,[&](const std::string& s){out.Profile.Names.emplace_back(s);});}
  else{if(replace)out.Profile.Devices.clear();Tokens(value,[&](const std::string& s){out.Profile.Devices.push_back(Hex(s.c_str()));});}
  return true;
 }return false;
}
void Parse_Graphics_Profile(Graphics_Profile_Database& db,Graphics_Profile_Entry& to,engine_xml::Document& doc,std::uint8_t* known_screens){
 if(!doc.Root||!doc.Selected)throw std::invalid_argument("Graphics profile XML node");Graphics_Profile_Entry staged{to.Detail,to.Name};staged.Name.Assign(Node_Name(*doc.Selected));std::uint8_t screens=known_screens?*known_screens:7;
 Walk(*doc.Selected,[&](const engine_xml::Node& node){const auto key=Upper(node.Name?node.Name:""),value=Upper(node.Text?node.Text:"");if(value.empty())return;
  if(value=="TBD"){std::fprintf(stderr,"Graphics detail %s is TBD\n",key.c_str());return;}
  if(key=="BASED_ON"){if(Find_Graphics_Profile(db,Hash(value),staged.Detail))screens=7;else std::fprintf(stderr,"Graphics detail %s: missing parent %s\n",staged.Name.c_str(),value.c_str());}
  else if(Assign_Graphics_Detail_Property(staged.Detail,key,value)){if(key=="SCREENRESOLUTIONWIDTH")screens|=1;if(key=="SCREENRESOLUTIONHEIGHT")screens|=2;if(key=="SCREENAALEVEL")screens|=4;}
  else std::fprintf(stderr,"Unprocessed graphics detail property %s\n",key.c_str());
 });to.Detail=staged.Detail;to.Name.Swap(staged.Name);if(known_screens)*known_screens=screens;
}
void Parse_Hardware_Configuration(Hardware_Configuration& to,engine_xml::Document& doc){
 if(!doc.Root||!doc.Selected)throw std::invalid_argument("Hardware configuration XML node");Hardware_Configuration staged=to;staged.Name.Assign(Node_Name(*doc.Selected));
 Walk(*doc.Selected,[&](const engine_xml::Node& node){const auto key=Upper(node.Name?node.Name:""),value=Upper(node.Text?node.Text:"");if(value.empty())return;if(value=="TBD")std::fprintf(stderr,"Hardware configuration %s is TBD\n",key.c_str());else if(!Assign_Hardware_Property(staged,key,value))std::fprintf(stderr,"Unprocessed hardware configuration property %s\n",key.c_str());});std::swap(to,staged);
}
Hardware_Profile Copy_Hardware_Profile(const void* raw){const auto& from=*static_cast<const Hardware_View*>(raw);Hardware_Profile out;out.Name.Assign({from.Name.c_str(),std::size_t(from.Name.Size)});out.Default_Detail=from.Default_Detail;
 for(auto* s=from.Names.First;s!=from.Names.Last;++s)out.Names.emplace_back(std::string_view{s->c_str(),std::size_t(s->Size)});
 out.Texture_Megabytes=from.Texture_Megabytes;out.Cpu_GHz=from.Cpu_GHz;out.Pixel_Version=from.Pixel_Version;out.Vertex_Version=from.Vertex_Version;std::copy_n(from.Fill,4,out.Fill);out.Vertex_Rate=from.Vertex_Rate;out.Vendor=from.Vendor;
 if(from.Devices.First!=from.Devices.Last)out.Devices.assign(from.Devices.First,from.Devices.Last);return out;
}
void Append_Hardware_Profile(Graphics_Profile_Database& db,const void* raw){auto copy=Copy_Hardware_Profile(raw);const auto selected=db.Selected?std::size_t(db.Selected-db.Hardware.data()):SIZE_MAX;db.Hardware.push_back(std::move(copy));if(selected!=SIZE_MAX)db.Selected=db.Hardware.data()+selected;}
bool Find_Graphics_Profile(const Graphics_Profile_Database& db,std::uint32_t key,Graphics_Detail& out)noexcept{const auto it=db.Details.find(key);if(it==db.Details.end())return false;out=it->second;return true;}
bool Selected_Graphics_Profile(const Graphics_Profile_Database& db,std::uint32_t index,Graphics_Detail& out)noexcept{
 if(!db.Selected||index>=db.Selected->Names.size())return false;const auto& name=db.Selected->Names[index];if(!name.Size)return false;const auto hash=leaf::crc32_bytes_Entry(name.c_str(),std::uint32_t(name.Size),0);return Find_Graphics_Profile(db,hash,out);
}
bool Match_Hardware_Profile(Graphics_Profile_Database& db,const void* raw){const auto& hardware=*static_cast<const Hardware_View*>(raw);
 for(auto& profile:db.Hardware){
  if(!(hardware.Texture_Megabytes>=profile.Texture_Megabytes&&hardware.Cpu_GHz>=profile.Cpu_GHz&&hardware.Fill[1]>=profile.Fill[1]&&hardware.Fill[2]>=profile.Fill[2]&&hardware.Fill[3]>=profile.Fill[3]&&hardware.Vertex_Rate>=profile.Vertex_Rate))continue;
  bool matches=false;if(profile.Vendor==-1){matches=profile.Devices.empty();if(!matches)std::fprintf(stderr,"Hardware configuration %s has devices without a vendor\n",profile.Name.c_str());}
  else if(profile.Vendor==hardware.Vendor){matches=profile.Devices.empty();if(!matches&&hardware.Devices.First!=hardware.Devices.Last)matches=std::find(profile.Devices.begin(),profile.Devices.end(),*hardware.Devices.First)!=profile.Devices.end();}
  if(matches&&profile.Pixel_Version<=hardware.Pixel_Version&&profile.Vertex_Version<=hardware.Vertex_Version){auto copy=Copy_Hardware_Profile(raw);std::swap(db.Captured,copy);db.Selected=&profile;return true;}
 }std::fprintf(stderr,"No matching XML hardware profile;using built-in graphics settings\n");return false;
}
bool Load_Graphics_Profiles(Graphics_Profile_Database& db,const game_stl::String& filename,bool only_newer){
 const std::string path(filename.c_str(),std::size_t(filename.Size));Profile_Text staged_name(path);std::uint64_t timestamp=db.Timestamp;
 if(only_newer){FileClass file(path.c_str());const bool open=file.FileClass::Open(0,false);const auto date=open?file.FileClass::Get_Date_Time():0;if(open)file.FileClass::Close();if(date<=db.Timestamp){db.Filename.Swap(staged_name);db.Loaded=1;return true;}timestamp=date;}
 engine_xml::Document doc;struct Cleanup{engine_xml::Document& D;~Cleanup(){engine_xml::Clear(D);}}cleanup{doc};if(engine_xml::Load(doc,path,true)!=0)return false;
 if(!doc.Root||doc.Root->Children.ActiveCount<2)return false;auto* details=doc.Root->Children.Vector[0];auto* hardware=doc.Root->Children.Vector[1];
 if(!details->Children.ActiveCount||!hardware->Children.ActiveCount)return false;
 Graphics_Profile_Database staged;Graphics_Profile_Entry entry{};std::uint8_t screens=0;
 for(int i=0;i<details->Children.ActiveCount;++i){doc.Selected=details->Children.Vector[i];Reset_Graphics_Detail(entry.Detail);Parse_Graphics_Profile(staged,entry,doc,&screens);if(screens!=7){std::fprintf(stderr,"Graphics profile %s has undefined screen choices\n",entry.Name.c_str());return false;}staged.Details.insert_or_assign(Hash({entry.Name.c_str(),std::size_t(entry.Name.Size)}),entry.Detail);}
 for(int i=0;i<hardware->Children.ActiveCount;++i){doc.Selected=hardware->Children.Vector[i];Hardware_Configuration config;Parse_Hardware_Configuration(config,doc);config.Profile.Name=config.Name;staged.Hardware.push_back(std::move(config.Profile));}
 db.Details.swap(staged.Details);db.Hardware.swap(staged.Hardware);db.Selected=nullptr;db.Filename.Swap(staged_name);db.Timestamp=timestamp;db.Loaded=1;return true;
}
}
