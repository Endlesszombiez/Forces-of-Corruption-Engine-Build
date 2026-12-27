// From an x64 developer prompt at the project root:
// cl /std:c++20 /EHsc /O2 /I src /DREIMPL_ALLOCATION_FAULT_TESTING /Fobuild\ /Fe:build\test_xml.exe tools\test_xml.cpp src\game\xml\document.cpp src\game\foundation\memory.cpp ole32.lib xmllite.lib
#include "game/xml/document.hpp"
#include "game/foundation/memory.hpp"
#include <cstdio>
#include <cstring>
#include <new>
#include <stdexcept>
#include <string_view>

namespace {
using namespace engine_xml;
using namespace foundation::testing;
void require(bool ok,const char* detail){
    if(!ok)throw std::runtime_error(detail);
}
struct Fixture {
    Document doc;
    ~Fixture(){Clear(doc);}
    std::uint32_t parse(std::string_view bytes,bool trim=true){
        return Parse(doc,bytes.data(),bytes.size(),trim);
    }
};
constexpr std::string_view sample =
    "<Root> before <A k='&amp;' other=''> \t ab<!--gap--><![CDATA[ c ]]>&lt;  "
    "<B/><C id='2'> d </C>ignored</A><D/><E>   </E></Root>";

void check_tree(){
    Fixture f;
    for(bool trim:{false,true}){
        require(!f.parse(sample,trim),"parse sample");
        auto& d=f.doc;
        auto* a=d.Selected;
        require(d.Root && !d.Root->Parent && d.Root->Children.ActiveCount==3 &&
                d.Root->Children[0]==a && a->Parent==d.Root && a->SiblingIndex==0,"root and selection");
        require(d.Trim==static_cast<std::uint8_t>(trim) && d.Cursor==d.End && d.End>d.Buffer,"document cursor");
        require(!std::strcmp(d.Root->Text,trim?"before":" before "),"parent leading text");
        require(!std::strcmp(a->Text,trim?"ab c <":" \t ab c <  "),"text across comments and CDATA");
        require(a->Attributes.ActiveCount==2 && !std::strcmp(a->Attributes[0].Key,"k") &&
                !std::strcmp(a->Attributes[0].Value,"&") && !std::strcmp(a->Attributes[1].Key,"other") &&
                !*a->Attributes[1].Value,"attribute order and empty value");
        require(a->Children.ActiveCount==2 && !*a->Children[0]->Text && a->Children[1]->Parent==a &&
                a->Children[1]->SiblingIndex==1 && !std::strcmp(a->Children[1]->Text,trim?"d":" d "),"nested content");
        require(!std::strcmp(d.Root->Children[1]->Name,"D") && !*d.Root->Children[1]->Text &&
                !std::strcmp(d.Root->Children[2]->Text,trim?"":"   "),"empty and whitespace siblings");
    }
}

void check_encoding(){
    Fixture f;
    require(!f.parse("<?xml version='1.0' encoding='ASCII'><r><a>ok</a></r>"),"legacy ASCII declaration");
    require(!f.parse("<r><a>\x93word\x94</a></r>") &&
            !std::strcmp(f.doc.Selected->Text,"\xe2\x80\x9cword\xe2\x80\x9d"),"Windows-1252 fallback");
    require(!f.parse("<r xmlns:p='urn:p'><p:\xc3\xa9 a='x&#x1F600;'>a&#x1F600;b</p:\xc3\xa9></r>") &&
            !std::strcmp(f.doc.Selected->Name,"p:\xc3\xa9") &&
            !std::strcmp(f.doc.Selected->Attributes[0].Value,"x\xf0\x9f\x98\x80") &&
            !std::strcmp(f.doc.Selected->Text,"a\xf0\x9f\x98\x80" "b"),"UTF-8 and surrogate pairs");
    for(bool big:{false,true}){
        std::string bytes;
        for(char16_t c:std::u16string_view(u"\ufeff<?xml version='1.0'><r><a>abc\u03a9</a></r>")){
            bytes.push_back(static_cast<char>(big?c>>8:c));
            bytes.push_back(static_cast<char>(big?c:c>>8));
        }
        require(!f.parse(bytes) && !std::strcmp(f.doc.Selected->Text,"abc\xce\xa9"),"legacy UTF-16 declaration");
    }
}

void check_failure(){
    Fixture f;
    require(!f.parse("<r><x>kept</x></r>"),"initial document");
    f.doc.Filename="fixture";
    const auto prior=f.doc;
    const auto blocks=Outstanding_Allocations();
    auto unchanged=[&](){
        require(Outstanding_Allocations()==blocks && f.doc.Root==prior.Root && f.doc.Selected==prior.Selected &&
                f.doc.Buffer==prior.Buffer && f.doc.Cursor==prior.Cursor && f.doc.End==prior.End &&
                f.doc.Line==prior.Line && f.doc.Column==prior.Column && f.doc.Filename==prior.Filename &&
                f.doc.Trim==prior.Trim && !std::strcmp(f.doc.Selected->Text,"kept"),"failure changed document or leaked");
    };
    for(auto bad:{"","<r/>","<r>text</r>","<r><a></r>","<r><a x='1' x='2'/></r>",
                  "<!DOCTYPE r [<!ENTITY x 'bad'>]><r><a>&x;</a></r>"}){
        require(f.parse(bad,false)==Invalid,"invalid XML accepted");
        unchanged();
    }
    for(unsigned i=0;i<64;++i){
        Fail_Allocation_After(i);
        try{
            const auto status=f.parse(sample,false);
            Disable_Allocation_Failure();
            require(!status && i>5,"allocation sweep");
            return;
        }catch(const std::bad_alloc&){
            Disable_Allocation_Failure();
            unchanged();
        }
    }
    throw std::runtime_error("allocation sweep never finished");
}

void check_growth(){
    Fixture f;
    std::string xml="<r>";
    for(int i=0;i<30000;++i)xml+="<x v='1'>abc</x>";
    xml+="</r>";
    require(!f.parse(xml) && f.doc.Root->Children.ActiveCount==30000,"wide tree");
    for(int i=0;i<30000;++i){
        const auto* child=f.doc.Root->Children[i];
        require(child->SiblingIndex==i && child->Parent==f.doc.Root && !std::strcmp(child->Text,"abc") &&
                !std::strcmp(child->Attributes[0].Value,"1"),"growth changed node");
    }
    xml.clear();
    for(int i=0;i<3000;++i)xml+="<x>";
    for(int i=0;i<3000;++i)xml+="</x>";
    require(!f.parse(xml),"deep tree");
}
}

int main(){
    check_tree();
    check_encoding();
    check_failure();
    check_growth();
    require(!Outstanding_Allocations(),"unreleased document storage");
    std::puts("XML document, encoding, growth and allocation rollback tests passed");
}
