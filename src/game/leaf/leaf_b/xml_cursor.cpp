// Production XML cursors share the native parser's layout and owned node tree.
#include "game/xml/document.hpp"
#include "core/hook.hpp"
#include <cstring>
namespace engine_xml {
namespace {
struct Cursor {Node* Selected;Node* Root;};
std::uint32_t valid(const Cursor* c){if(!c||!c->Root)return NoDocument;return c->Selected?0:NoNode;}
}
std::uint32_t Name(void* self,std::string* out){auto* c=static_cast<Cursor*>(self);const auto error=valid(c);if(error)return error;if(!out)return Invalid;out->assign(c->Selected->Name?c->Selected->Name:"");return 0;}
std::uint32_t Text(void* self,std::string* out){auto* c=static_cast<Cursor*>(self);const auto error=valid(c);if(error)return error;if(!out)return Invalid;out->assign(c->Selected->Text?c->Selected->Text:"");return 0;}
std::uint32_t Enter(void* self){auto* c=static_cast<Cursor*>(self);const auto error=valid(c);if(error)return error;const auto& v=c->Selected->Children;if(v.ActiveCount<=0||!v.Vector||!v.Vector[0])return NoChildren;c->Selected=v.Vector[0];return 0;}
std::uint32_t Leave(void* self){auto* c=static_cast<Cursor*>(self);const auto error=valid(c);if(error)return error;c->Selected=c->Selected->Parent;return 0;}
std::uint32_t Next(void* self){auto* c=static_cast<Cursor*>(self);const auto error=valid(c);if(error)return error;auto* n=c->Selected;auto* p=n->Parent;
    if(!p||!p->Children.Vector||n->SiblingIndex<0||n->SiblingIndex>=p->Children.ActiveCount-1)return NoNode;
    auto* next=p->Children.Vector[n->SiblingIndex+1];if(!next)return NoNode;c->Selected=next;return 0;}
bool Has_Children(void* self){auto* c=static_cast<Cursor*>(self);return !valid(c)&&c->Selected->Children.ActiveCount>0&&c->Selected->Children.Vector;}
bool Lookup(void* self,const char* key,void* output){auto* c=static_cast<Cursor*>(self);if(valid(c)||!key||!output)return false;
    const auto& v=c->Selected->Attributes;if(!v.Vector)return false;
    for(int i=0;i<v.ActiveCount;++i){const auto& a=v.Vector[i];if(a.Key&&std::strcmp(a.Key,key)==0){static_cast<std::string*>(output)->assign(a.Value?a.Value:"");return true;}}return false;}
}
namespace leaf {
std::uint32_t Xml_Cursor_Get_Name(void* p,std::string* out){return engine_xml::Name(p,out);}
std::uint32_t Xml_Cursor_Get_Text(void* p,std::string* out){return engine_xml::Text(p,out);}
std::uint32_t Xml_Cursor_Next_Sibling(void* p){return engine_xml::Next(p);}
std::uint32_t Xml_Cursor_Enter_First_Child_KS_Entry(void* p){return engine_xml::Enter(p);}
std::uint32_t Xml_Cursor_Exit_To_Parent_KS_Entry(void* p){return engine_xml::Leave(p);}
bool Lookup_Text_Attribute_BP(void* p,const char* key,void* out){return engine_xml::Lookup(p,key,out);}
}
REIMPL_REPLACE(0x140239bf0,engine_xml::Name);
REIMPL_REPLACE(0x140239c50,engine_xml::Text);
REIMPL_REPLACE(0x140239cd0,engine_xml::Enter);
REIMPL_REPLACE(0x140239d10,engine_xml::Leave);
REIMPL_REPLACE(0x140239d40,engine_xml::Next);
REIMPL_REPLACE(0x140239e70,engine_xml::Has_Children);
REIMPL_REPLACE(0x140239d90,engine_xml::Lookup);
