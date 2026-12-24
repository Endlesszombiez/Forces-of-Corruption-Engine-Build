#pragma once
#include "dialog_storage.hpp"
#include "gadget.hpp"
#include "editbox.hpp"
#include "combobox.hpp"
#include "pushbutton.hpp"
#include "text_gadget.hpp"
#include "game/gui/resource_script.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/utf8.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include <memory>
#include <stdexcept>
#include <string_view>

namespace engine::ui {
// Parse against a local cursor; publish only after the complete child is linked.
// An optional sentinel preserves the legacy leaf ABI for direct callers.
class RC_Control_Cursor {
    gui::script::Token_Node* Current;
    gui::script::Token_Node* End;
public:
    RC_Control_Cursor(gui::script::Token_Node* p, gui::script::Token_Node* end):Current(p),End(end) {}
    const gui::script::Token& Next() {
        if (!Current || Current==End) throw std::invalid_argument("Truncated GUI control declaration");
        const auto& value=Current->Value;Current=Current->Next;return value;
    }
    gui::script::Token_Node* Position() const noexcept {return Current;}
    bool Has_Style() const noexcept {return Current && Current!=End && Current->Value.Kind==0x23;}
    void Fields(Gadget& p) {
        const auto& caption=Next();
        if(caption.Kind==15 || caption.Kind==16 || caption.Kind>=17)throw std::invalid_argument("Expected GUI caption");
        const auto wide=foundation::UTF8_To_Wide(std::string_view(caption.Text.c_str(),caption.Text.Size));
        leaf::Assign_Wide_Text_TC(&p.Text,wide.data(),wide.size());
        const auto& id=Next();
        if(id.Kind!=2 && id.Kind!=10 && id.Kind!=24)throw std::invalid_argument("Expected GUI identifier");
        p.Id=static_cast<std::int32_t>(id.Number);
        leaf::Assign_String_TA(&p.Name,id.Text.c_str(),id.Text.Size);
        for(unsigned i=0;i<4;++i) {
            const auto& token=Next();
            if(token.Kind!=2 && token.Kind!=10 && token.Kind!=24)
                throw std::invalid_argument("Invalid GUI control coordinate");
            p.Pixels[i]=static_cast<std::int32_t>(token.Number);
            p.Geometry[i]=static_cast<float>(p.Pixels[i])/((i&1)?768.f:1024.f);
        }
    }
};
struct RC_Control_Delete {
    void operator()(void* p) const {
        reinterpret_cast<void*(*)(void*,std::uint32_t)>((*static_cast<void***>(p))[0])(p,1);
    }
};
inline void Publish_RC_Control(Dialog& parent,void* value) {
    if(parent.Children.Size==0xaaaaaaaaaaaaaaaULL) throw std::length_error("Dialog child list too long");
    struct Child {game_stl::ListNode Links;void* Value;};
    auto* node=static_cast<Child*>(game_stl::Game_New(sizeof(Child)));
    auto* head=parent.Children.Head;node->Value=value;
    node->Links.Next=head;node->Links.Prev=head->Prev;
    head->Prev->Next=&node->Links;head->Prev=&node->Links;++parent.Children.Size;
}
// Attachment adds a known suffix without invoking user callbacks. Roll back dialog ownership in reverse order.
class Dialog_Child_Transaction {
    Dialog& Parent;std::uint64_t Count;bool Committed=false;
public:
    explicit Dialog_Child_Transaction(Dialog& parent):Parent(parent),Count(parent.Children.Size){}
    void Commit() noexcept{Committed=true;}
    ~Dialog_Child_Transaction(){if(Committed)return;while(Parent.Children.Size>Count){auto* node=Parent.Children.Head->Prev;auto* value=*reinterpret_cast<void**>(reinterpret_cast<unsigned char*>(node)+0x10);node->Prev->Next=node->Next;node->Next->Prev=node->Prev;--Parent.Children.Size;game_stl::Game_Delete(node,0x18);RC_Control_Delete{}(value);}}
};
inline void Parse_RC_Pushbutton(Dialog& parent,gui::script::Token_Node*& cursor,gui::script::Token_Node* end=nullptr) {
    RC_Control_Cursor input(cursor,end);
    if(input.Next().Kind!=0x11) throw std::invalid_argument("Expected PUSHBUTTON");
    std::unique_ptr<void,decltype(&foundation::Deallocate)> raw(game_stl::Game_New(sizeof(Pushbutton)),foundation::Deallocate);
    Construct_Pushbutton(raw.get());
    std::unique_ptr<void,RC_Control_Delete> owned(raw.release());
    auto& p=*static_cast<Pushbutton*>(owned.get());p.Base.Style=3;input.Fields(p.Base);
    while(input.Has_Style()) {
        const auto& token=input.Next();const std::string_view style(token.Text.c_str(),token.Text.Size);
        if(style=="BS_LEFT")p.Alignment=0;
        else if(style=="BS_RIGHT")p.Alignment=1;
        else if(style=="BS_CENTER")p.Alignment=2;
    }
    Publish_RC_Control(parent,&p);owned.release();cursor=input.Position();
}
inline void Parse_RC_Text(Dialog& parent,gui::script::Token_Node*& cursor,gui::script::Token_Node* end=nullptr) {
    RC_Control_Cursor input(cursor,end);const auto& keyword=input.Next();
    if(keyword.Kind!=0x12) throw std::invalid_argument("Expected text control");
    const std::string_view name(keyword.Text.c_str(),keyword.Text.Size);
    const int style=name=="RTEXT"?1:name=="CTEXT"?2:0;
    std::unique_ptr<void,decltype(&foundation::Deallocate)> raw(game_stl::Game_New(sizeof(Text_Gadget)),foundation::Deallocate);
    Construct_Text_Gadget(raw.get());
    std::unique_ptr<void,RC_Control_Delete> owned(raw.release());
    auto& p=*static_cast<Text_Gadget*>(owned.get());p.Base.Style=style;input.Fields(p.Base);
    Publish_RC_Control(parent,&p);owned.release();cursor=input.Position();
}
inline void Parse_RC_Editbox(Dialog& parent,gui::script::Token_Node*& cursor,gui::script::Token_Node* end=nullptr){
    RC_Control_Cursor input(cursor,end);if(input.Next().Kind!=0x13)throw std::invalid_argument("Expected EDITTEXT");
    std::unique_ptr<void,decltype(&foundation::Deallocate)> raw(game_stl::Game_New(sizeof(Editbox)),foundation::Deallocate);Construct_Editbox(raw.get());std::unique_ptr<void,RC_Control_Delete> owned(raw.release());auto& p=*static_cast<Editbox*>(owned.get());p.Base.Style=9;
    const auto& id=input.Next();if(id.Kind!=2 && id.Kind!=10 && id.Kind!=24)throw std::invalid_argument("Expected editbox identifier");p.Base.Id=static_cast<std::int32_t>(id.Number);leaf::Assign_String_TA(&p.Base.Name,id.Text.c_str(),id.Text.Size);
    for(unsigned i=0;i<4;++i){const auto& token=input.Next();if(token.Kind!=2 && token.Kind!=10 && token.Kind!=24)throw std::invalid_argument("Invalid editbox coordinate");p.Base.Pixels[i]=static_cast<std::int32_t>(token.Number);p.Base.Geometry[i]=static_cast<float>(p.Base.Pixels[i])/((i&1)?768.f:1024.f);}
    while(input.Position() && input.Position()!=end){const auto kind=input.Position()->Value.Kind;if(kind-0x21u>=9 && kind!=7)break;const auto& token=input.Next();const std::string_view text(token.Text.c_str(),token.Text.Size);if(text=="ES_CENTER")p.Alignment=2;else if(text=="ES_RIGHT")p.Alignment=1;}
    Publish_RC_Control(parent,&p);owned.release();cursor=input.Position();
}
inline void Parse_RC_Combobox(Dialog& parent,gui::script::Token_Node*& cursor,gui::script::Token_Node* end=nullptr){
    RC_Control_Cursor input(cursor,end);if(input.Next().Kind!=0x14)throw std::invalid_argument("Expected COMBOBOX");
    std::unique_ptr<void,decltype(&foundation::Deallocate)> raw(game_stl::Game_New(sizeof(Combobox)),foundation::Deallocate);Construct_Combobox(raw.get());std::unique_ptr<void,RC_Control_Delete> owned(raw.release());auto& p=*static_cast<Combobox*>(owned.get());p.Base.Style=12;
    const auto& id=input.Next();if(id.Kind!=2 && id.Kind!=10 && id.Kind!=24)throw std::invalid_argument("Expected combobox identifier");p.Base.Id=static_cast<std::int32_t>(id.Number);leaf::Assign_String_TA(&p.Base.Name,id.Text.c_str(),id.Text.Size);
    for(unsigned i=0;i<4;++i){const auto& token=input.Next();if(token.Kind!=2 && token.Kind!=10 && token.Kind!=24)throw std::invalid_argument("Invalid combobox coordinate");p.Base.Pixels[i]=static_cast<std::int32_t>(token.Number);p.Base.Geometry[i]=static_cast<float>(p.Base.Pixels[i])/((i&1)?768.f:1024.f);}
    while(input.Position() && input.Position()!=end){const auto kind=input.Position()->Value.Kind;if(kind-0x21u>=9 && kind!=7)break;input.Next();}
    Publish_RC_Control(parent,&p);owned.release();cursor=input.Position();
}
void Parse_RC_Group(void* parser,Dialog&,gui::script::Token_Node*&,gui::script::Token_Node* end=nullptr);
}

namespace leaf {void Parse_Dialog_Control_Bounded_VA(void*,void*,void*,engine::gui::script::Token_Node*);}
