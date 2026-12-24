#include "dialog_storage.hpp"
#include "game/leaf/leaf_e/leaf_e.hpp"
#include <bit>
#include "gadget.hpp"
#include "game/render/draw_queue.hpp"
#include "game/render/render_thread.hpp"
#include "game/text/text_record.hpp"
#include "game/foundation/wide_strings.hpp"
#include "game/foundation/string_case.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include <algorithm>
#include <cstring>
namespace engine::ui {
namespace {
struct Node {Node* Next;Node* Previous;Dialog* Value;};
struct Manager {std::uint8_t Padding[0x90];Node* Head;std::uint64_t Count;};
static_assert(sizeof(Node)==0x18 && offsetof(Manager,Head)==0x90);
}
void* Find_Visible_Dialog_By_Id(void* manager,std::uint32_t id){
 return leaf_e::ObjectList_Find_By_Key(static_cast<leaf_e::ObjectListOwner*>(manager),std::bit_cast<std::int32_t>(id));
}
void* Assign_Dialog_Style(void* destination,const void* source){
 auto& d=*static_cast<Dialog_Style*>(destination);const auto& s=*static_cast<const Dialog_Style*>(source);
 if(&d!=&s)foundation::Assign_Wide_String(&d.Name,s.Name.c_str(),s.Name.Size);
 d.Font=s.Font;d.Height=s.Height;
 std::memmove(d.Foreground,s.Foreground,sizeof d.Foreground);std::memmove(d.Background,s.Background,sizeof d.Background);
 d.Flag4c=s.Flag4c;d.Flag4d=s.Flag4d;d.Scale=s.Scale;d.Value54=s.Value54;return destination;
}
void* Find_Open_Dialog(void* manager,const void* name){
 auto& m=*static_cast<Manager*>(manager);const auto& key=*static_cast<const game_stl::String*>(name);
 if(m.Count)for(auto* n=m.Head->Next;n!=m.Head;n=n->Next)
  if(!n->Value->Closed && !foundation::Compare_Case_Insensitive(n->Value->Name.c_str(),key.c_str()))return n->Value;
 return nullptr;
}
void Close_All_Dialogs(void* manager){
 auto& m=*static_cast<Manager*>(manager);
 if(m.Count)for(auto* n=m.Head->Next;n!=m.Head;n=n->Next)n->Value->Closed=1;
}
Dialog_Owner Create_Dialog(void* manager){
 auto* memory=static_cast<Dialog*>(game_stl::Game_New(sizeof(Dialog)));
 std::memset(memory,0,sizeof(Dialog));
 try{leaf::Construct_Text_State_KP(memory,manager);}catch(...){game_stl::Game_Delete(memory,sizeof(Dialog));throw;}
 return Dialog_Owner(memory,&Delete_Dialog);
}
void Delete_Dialog_And_Notify(Dialog* d){
 if(!d)return;
 if(graphics::Render_Thread_Id()!=0 && !graphics::Is_Render_Thread())throw std::logic_error("Dialog close requires renderer thread");
 graphics::Require_Draw_Queue_Mutation();text::Require_Text_Record_Observer_Mutation();
 Dialog_Owner owner(d,&Delete_Dialog);
 struct Node {Node* Next;Node* Previous;Gadget* Value;};
 auto* head=reinterpret_cast<Node*>(d->Children.Head);
 for(auto* n=head->Next;n!=head;n=n->Next)if(auto* child=n->Value){
  child->Parent=nullptr;child->Link=0;
  reinterpret_cast<void*(*)(void*,std::uint32_t)>(child->Vtable[0])(child,1);n->Value=nullptr;
 }
 for(auto* n=head->Next;n!=head;){auto* next=n->Next;game_stl::Game_Delete(n,0x18);n=next;}
 head->Next=head->Previous=head;d->Children.Size=0;d->Active=nullptr;d->Cursor=d->Children.Head;
 if(d->Callback){
  struct Message_Owner {Dialog_Close_Message Value{};
   Message_Owner(){Value.Text.Capacity=15;Value.Wide.Capacity=7;}
   ~Message_Owner(){game_stl::Tidy(&Value.Wide);game_stl::Tidy(&Value.Text);}
  } message;
  reinterpret_cast<void(*)(void*)>(d->Callback)(&message.Value);
 }
}
void Delete_Dialog(Dialog* d){if(d){leaf::Destroy_Dialog_OK(d);game_stl::Game_Delete(d,sizeof(Dialog));}}
}
namespace leaf {
void* Construct_Text_State_KP(void* self,void* context){
 auto& d=*static_cast<engine::ui::Dialog*>(self);
 d.Name.Pointer=nullptr;game_stl::Construct_Empty(&d.Name);d.Title.Pointer=nullptr;d.Title.Size=0;d.Title.Capacity=7;
 d.Style.Name.Pointer=nullptr;d.Style.Name.Size=0;d.Style.Name.Capacity=7;
 d.Style.Font=nullptr;d.Style.Height=0;
 std::fill_n(d.Style.Foreground,4,1.f);std::fill_n(d.Style.Background,4,1.f);
 d.Style.Flag4c=d.Style.Flag4d=0;d.Style.Scale=1;d.Style.Value54=0;
 d.Owner=context;d.X=d.Y=d.Width=d.Height=0;d.Children.Head=nullptr;d.Children.Size=0;
 auto* head=static_cast<game_stl::ListNode*>(game_stl::Game_New(0x18));head->Next=head;head->Prev=head;d.Children.Head=head;
 d.Id=-1;d.Active=nullptr;d.Callback=nullptr;d.Closed=d.Dirty=0;d.Flags=0x100;d.FlagF2=0;
 d.Cursor=head;d.Scale=1;d.Position=0;d.BoundsA=d.BoundsB=0;
 d.RectFirst=d.RectLast=d.RectEnd=nullptr;d.Fade=1;d.Enabled=1;return self;
}
std::uint32_t Tidy_Texture_Rectangles_MP(void* self){
 auto& v=*static_cast<game_stl::Vector<engine::graphics::Texture_Rect>*>(self);
 if(v.First){for(auto* item=v.First;item!=v.Last;++item)
  reinterpret_cast<void*(*)(void*,std::uint32_t)>(item->Base.Vtable[0])(item,0);
  game_stl::Free_Storage(&v);
 }return 0;
}
void Destroy_Dialog_OK(void* self){
 auto& d=*static_cast<engine::ui::Dialog*>(self);
 d.Owner=nullptr;d.Name.Size=0;(d.Name.Capacity>=16?d.Name.Pointer:d.Name.Buffer)[0]=0;
 d.Id=-1;d.Title.Size=0;(d.Title.Capacity>=8?d.Title.Pointer:d.Title.Buffer)[0]=0;
 d.Active=d.Callback=nullptr;d.Closed=d.Dirty=0;d.Flags=static_cast<std::uint16_t>(d.Flags&0xff00);
 d.Scale=1;d.Position=0;d.BoundsA=d.BoundsB=0;d.Fade=0;
 struct Node {Node* Next;Node* Previous;void* Value;};
 auto* head=reinterpret_cast<Node*>(d.Children.Head);
 if(d.Children.Size)for(auto* node=head->Next;node!=head;node=node->Next)
  if(node->Value)reinterpret_cast<void*(*)(void*,std::uint32_t)>((*static_cast<void***>(node->Value))[0])(node->Value,1);
 // Match recovered order: child objects, child nodes, frame rectangles, sentinel.
 for(auto* node=head->Next;node!=head;){auto* next=node->Next;game_stl::Game_Delete(node,0x18);node=next;}
 head->Next=head;head->Previous=head;d.Children.Size=0;
 Tidy_Texture_Rectangles_MP(&d.RectFirst);
 game_stl::Game_Delete(head,0x18);d.Children.Head=nullptr;d.Cursor=nullptr;
 game_stl::Tidy(&d.Style.Name);game_stl::Tidy(&d.Title);game_stl::Tidy(&d.Name);
}
}
REIMPL_REPLACE(0x1401e03f0,leaf::Construct_Text_State_KP);
REIMPL_REPLACE(0x1401e05d0,leaf::Destroy_Dialog_OK);
REIMPL_REPLACE(0x1401cb190,leaf::Tidy_Texture_Rectangles_MP);
REIMPL_REPLACE(0x1401c0a60,engine::ui::Assign_Dialog_Style);
REIMPL_REPLACE(0x1401c28c0,engine::ui::Find_Open_Dialog);
REIMPL_REPLACE(0x1401c1e00,engine::ui::Close_All_Dialogs);
