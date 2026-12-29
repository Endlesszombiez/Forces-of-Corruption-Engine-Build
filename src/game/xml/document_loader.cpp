#include "game/xml/document.hpp"
#include "game/application/content_title.hpp"
#include "game/io/content.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <cstdio>
#include <cstring>
#include <memory>
#include <vector>

namespace engine_xml {
namespace {
struct Free {void operator()(void* p)const noexcept{foundation::Deallocate(p);}};
// Repair only known shipped byte streams in the private read buffer.
// Modded documents are parsed as provided. FileClass and archive bytes
// remain unchanged for all readers.
std::string legacy_document(const char* data,std::size_t size,const std::string& path){
    struct Patch {
        std::size_t Size;
        std::uint64_t Fingerprint;
        const char* Wrong;
        const char* Correct;
        std::vector<std::size_t> Offsets;
    };
    // FNV-1a over the entire file before decoding. Replace from the end.
    // EaW SpaceUnitsCorvettes.xml declares a 20 s Turbo with 60 s recharge
    // but omits the gunboat's space countdown behavior. Without it the
    // modifier never expires and the native save lacks component 1158.
    // Attach the same standard behavior as the corvette. Leave both times,
    // HUD eligibility, event dispatch, and serialization to the engine.
    static const Patch gunboat{72191,0x937ac827f328907fULL,
        "<SpaceBehavior> SIMPLE_SPACE_LOCOMOTOR",
        "<SpaceBehavior> ABILITY_COUNTDOWN, SIMPLE_SPACE_LOCOMOTOR",{20986}};
    static const Patch patches[]{
        // GUIDialogs.xml and SurfaceFX.xml
        {185035,0x93b178b1d803e1b9ULL,"</Bottom_Color>","</Top_Color>",
            {145201,149548,149831,152529,152864,153205,153548,154682,181367}},
        {16499,0x463fbbb09b1d94bdULL,"</SoundFX_name>","</SoundFX_Name>",
            {7402,7618,7836,8128,8344,8563,8856,9072,9291,9574,9790,10014,10297,10513,10732}},
        // GoalFunctions and Goals. Never infer an AI goal from a closing tag.
        {6540,0x728d99dda5013769ULL,"</Fire_Hypervelocity>","</Fire_Magnepulse>",{3748}},
        {1859,0x609a063fb88b5c13ULL,"</Build_Assault_Forces_Greedy>","</Build_Space_Forces>",{316}},
        {595,0xf7cf2f8f4ef52bfaULL,"</Debug_Goal_Galactic>","</Debug_Goal_Galactic_3>",{463}},
        {7378,0xddf3a01eeba70a71ULL,"</Global_Exclusions>","</Is_Like>",{6633,7268}},
        {9625,0x66231ef934d202e2ULL,"</Space_Test_Goal>","</Space_Escort_Goal>",{2984}}
    };
    auto apply=[&](const Patch& patch)->std::string{
        if(size!=patch.Size)return {};
        std::uint64_t hash=14695981039346656037ULL;
        for(std::size_t i=0;i<size;++i)hash=(hash^static_cast<unsigned char>(data[i]))*1099511628211ULL;
        if(hash!=patch.Fingerprint)return {};
        std::string result(data,size);
        const auto length=std::strlen(patch.Wrong);
        for(auto p=patch.Offsets.rbegin();p!=patch.Offsets.rend();++p){
            if(result.compare(*p,length,patch.Wrong)!=0)return {};
            result.replace(*p,length,patch.Correct);
        }
        return result;
    };
    for(const auto& patch:patches)if(size==patch.Size){
        auto fixed=apply(patch);
        if(!fixed.empty())return fixed;
    }
    if(size==gunboat.Size&&engine::application::Base_Title()&&
       !_stricmp(path.c_str()+(path.find_last_of("/\\")+1),"SpaceUnitsCorvettes.xml")){
        auto fixed=apply(gunboat);
        if(!fixed.empty())std::fprintf(stderr,"Fork EaW compatibility: CORELLIAN_GUNBOAT space ABILITY_COUNTDOWN\n");
        return fixed;
    }
    return {};
}
}
std::uint32_t Load(Document& doc,const std::string& path,bool trim){
    std::string name(path);FileClass file(name);if(!file.Open(FILE_ACCESS_READ,false)){std::fprintf(stderr,"XML open failed: %s\n",name.c_str());return Invalid;}
    const auto size=file.Size();if(size>INT_MAX)return Invalid;
    std::unique_ptr<char,Free> bytes(static_cast<char*>(foundation::Allocate(size)));
    unsigned total=0;while(total<size){const auto got=file.Read(bytes.get()+total,size-total);if(got<=0)return Invalid;total+=got;}
    const auto fixed=legacy_document(bytes.get(),size,path);
    const auto result=fixed.empty()?Parse(doc,bytes.get(),size,trim):Parse(doc,fixed.data(),fixed.size(),trim);
    if(!result)doc.Filename.swap(name);
    return result;
}
}
namespace leaf {
std::uint32_t Parse_Xml_File_WI(void* self,const void* name,std::uint8_t trim){
    if(!self||!name)return engine_xml::Invalid;
    return engine_xml::Load(*static_cast<engine_xml::Document*>(self),*static_cast<const std::string*>(name),trim!=0);
}
void* Delete_XML_Node_VN(void* self,std::uint32_t flags){engine_xml::Delete_Node(static_cast<engine_xml::Node*>(self),(flags&1)!=0);return self;}
}
REIMPL_REPLACE(0x1402397d0,leaf::Parse_Xml_File_WI);
REIMPL_REPLACE(0x1401c0b50,leaf::Delete_XML_Node_VN);
