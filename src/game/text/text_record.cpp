#include "text_record.hpp"
#include "font_manager.hpp"
#include <map>
#include <vector>
#include "game/foundation/wide_strings.hpp"
#include "game/render/texture_wrapper.hpp"
#include "game/render/render_thread.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include <algorithm>
#include <cstring>
#include <stdexcept>
namespace engine::text {
struct Text_Record_Observer {
 Text_Record* Record;void* Context;void(*Rebuilt)(void*);void(*Prepare)(void*);
 Text_Record_Observer* Next;bool Dirty,Rebuild_Pending;std::uint32_t Width,Height;
};
namespace {
Text_Record_Observer* observers=nullptr;bool preparing_owners=false;
Text_Record_Observer* Observer(Text_Record* record) noexcept {
 for(auto* node=observers;node;node=node->Next)if(node->Record==record)return node;
 return nullptr;
}
}
void Require_Text_Record_Observer_Mutation(){if(preparing_owners)throw std::logic_error("Text owner mutation during preparation");}
Text_Record_Observation::Text_Record_Observation(Text_Record* record,void* context,void(*rebuilt)(void*),void(*prepare)(void*),bool replace) {
 Require_Text_Record_Observer_Mutation();if(!record)return;
 Record=record;Context=context;Rebuilt=rebuilt;Prepare=prepare;Replace=replace;
 if(!Observer(record))Pending=new(foundation::Allocate(sizeof(Text_Record_Observer))) Text_Record_Observer{record,context,rebuilt,prepare,nullptr,true,false,UINT32_MAX,UINT32_MAX};
}
Text_Record_Observation::~Text_Record_Observation(){foundation::Deallocate(Pending);}
void Text_Record_Observation::Commit() noexcept {
 if(!Record)return;
 auto* node=Observer(Record);const bool fresh=node==nullptr;
 if(!node){if(!Pending)std::terminate();Pending->Next=observers;observers=Pending;node=Pending;Pending=nullptr;}
 // A base constructor may have committed a child observer while this derived
 // association was staged. Replace it without allocating or duplicating owners.
 if(fresh || Replace){node->Context=Context;node->Rebuilt=Rebuilt;node->Prepare=Prepare;}node->Dirty=true;
 foundation::Deallocate(Pending);Pending=nullptr;
}
void Mark_Text_Record_Dirty(Text_Record* record){Require_Text_Record_Observer_Mutation();if(auto* node=Observer(record))node->Dirty=true;}
void Stop_Observing_Text_Record(Text_Record* record) {
 Require_Text_Record_Observer_Mutation();
 auto** link=&observers;while(*link){auto* node=*link;if(node->Record==record){*link=node->Next;foundation::Deallocate(node);return;}link=&node->Next;}
}
void Notify_Text_Record_Rebuilt(Text_Record* record) {
 if(auto* node=Observer(record)){node->Dirty=node->Rebuild_Pending=true;node->Rebuilt(node->Context);node->Rebuild_Pending=false;}
}
void Prepare_Text_Record_Owners() {
 if(!engine::graphics::Is_Render_Thread())throw std::logic_error("Text owner preparation requires renderer thread");
 if(preparing_owners)throw std::logic_error("Recursive text owner preparation");
 struct Scope{Scope(){preparing_owners=true;}~Scope(){preparing_owners=false;}} scope;
 // Callbacks may adjust geometry only; they cannot change this owner list.
 // Clean owners are scanned but invoke no virtual calls or resource operations.
 std::uint32_t width=0,height=0;leaf::Get_Render_Dimensions_LL(&width,&height,nullptr);
 for(auto* node=observers;node;node=node->Next)if(node->Dirty || node->Width!=width || node->Height!=height){
  if(node->Rebuild_Pending){node->Rebuilt(node->Context);node->Rebuild_Pending=false;}
  node->Prepare(node->Context);node->Width=width;node->Height=height;node->Dirty=false;
 }
}
Text_Registry& Text_Records(){static Text_Registry records;return records;}
namespace {
void Require_Resources(const Text_Record& value) {
 Require_Text_Record_Observer_Mutation();
 if((value.Texture || value.Shadow) && !engine::graphics::Is_Render_Thread())
  throw std::logic_error("Text record resources require the renderer thread");
}
int Find(Text_Record* record) {
 auto& r=Text_Records();for(int i=0;i<r.Count();++i)if(r[i]==record)return i;return -1;
}
void Remove_First(Text_Record* record) {
 auto& r=Text_Records();const auto index=Find(record);if(index<0)return;
 for(int i=index+1;i<r.Count();++i)r[i-1]=r[i];--r.ActiveCount;
}
void Remove_All(Text_Record* record) {
 auto& r=Text_Records();int out=0;
 for(int i=0;i<r.Count();++i)if(r[i]!=record)r[out++]=r[i];r.ActiveCount=out;
}
// A failed resource build must also leave the registry storage/order unchanged.
struct Registration {
 Text_Registry Fresh;
 explicit Registration(Text_Record* removing,bool append) {
  auto& r=Text_Records();const int count=r.Count()-(removing && Find(removing)>=0?1:0)+(append?1:0);
  if(count>r.VectorMax) {
   const auto cap=static_cast<unsigned>(r.VectorMax);
   foundation::resize_trivial_vector(Fresh.Storage(),cap+(std::max)(cap/10,10u),false,false);
   Fresh.ActiveCount=r.Count();std::copy_n(r.Vector,r.Count(),Fresh.Vector);
  }
 }
 void Commit(Text_Record* record,bool remove,bool append) noexcept {
  auto& r=Text_Records();
  if(Fresh.Vector){std::swap(r.Vector,Fresh.Vector);const int cap=r.VectorMax;r.VectorMax=Fresh.VectorMax;Fresh.VectorMax=cap;}
  if(remove)Remove_First(record);
  if(append)r.Vector[r.ActiveCount++]=record;
 }
};
struct Stage {
 Text_Record Value{};
 Stage(){Initialize_Text_Record(&Value);}
 ~Stage(){if(Value.Texture)Value.Texture->Release();if(Value.Shadow)Value.Shadow->Release();game_stl::Tidy(&Value.Text);}
 void Copy_Text(const game_stl::WString& source){foundation::Copy_Wide_String(&Value.Text,&source);}
 void Move_Text(Text_Record& dest)noexcept{game_stl::Tidy(&dest.Text);dest.Text=Value.Text;Value.Text.Size=0;Value.Text.Capacity=7;Value.Text.Buffer[0]=0;}
};
void Publish_Textures(Text_Record& dest,Text_Record& stage) {
 if(dest.Texture)dest.Texture->Release();dest.Texture=stage.Texture;stage.Texture=nullptr;
 // UC retains the old shadow unless a new shadow was actually produced.
 if(stage.Shadow){if(dest.Shadow)dest.Shadow->Release();dest.Shadow=stage.Shadow;stage.Shadow=nullptr;}
}
}
void* Initialize_Text_Record(void* self) {
 auto& r=*static_cast<Text_Record*>(self);r.Texture=r.Shadow=nullptr;r.Width=r.Height=0;r.Font=nullptr;
 r.Text.Pointer=nullptr;r.Text.Size=0;r.Text.Capacity=7;
 r.Extra=r.Expand=r.Justify=0;r.Target=0;r.Spacing=0;r.Outline=0;return self;
}
void* Construct_Text_Record(void* self,const void* input,void* font,std::uint8_t extra,std::uint8_t expand,std::uint32_t outline) {
 auto& source=*static_cast<const game_stl::WString*>(input);Stage stage;stage.Copy_Text(source);
 auto& v=stage.Value;v.Font=static_cast<Raster_Font*>(font);v.Extra=extra;v.Expand=expand;v.Outline=static_cast<std::int32_t>(outline);
 Registration registration(nullptr,source.Size!=0);
 if(source.Size)Rebuild_Text_Textures(&v);else if(v.Font)v.Height=v.Font->Height;
 auto& dest=*static_cast<Text_Record*>(self);std::memcpy(&dest,&v,offsetof(Text_Record,Padding43));
 std::memcpy(reinterpret_cast<char*>(&dest)+0x44,reinterpret_cast<const char*>(&v)+0x44,0x0c);Initialize_Text_Record(&v);
 registration.Commit(&dest,false,source.Size!=0);return self;
}
void* Copy_Text_Record(void* self,const void* input) {
 const auto& source=*static_cast<const Text_Record*>(input);Require_Resources(source);Stage stage;stage.Copy_Text(source.Text);
 Registration registration(nullptr,true);auto& v=stage.Value;
 v.Texture=source.Texture;if(v.Texture)v.Texture->AddRef();v.Width=source.Width;v.Height=source.Height;v.Font=source.Font;
 v.Extra=source.Extra;v.Expand=source.Expand;v.Spacing=source.Spacing;
 // The original left these construction fields indeterminate. Owned records
 // initialize Justify/Target/Outline to zero so later refresh reads valid state.
 auto& dest=*static_cast<Text_Record*>(self);std::memcpy(&dest,&v,offsetof(Text_Record,Padding43));std::memcpy(reinterpret_cast<char*>(&dest)+0x44,reinterpret_cast<const char*>(&v)+0x44,0x0c);Initialize_Text_Record(&v);
 registration.Commit(&dest,false,true);return self;
}
void* Assign_Text_Record(void* self,const void* input) {
 if(self==input)return self;
 auto& dest=*static_cast<Text_Record*>(self);const auto& source=*static_cast<const Text_Record*>(input);
 Require_Resources(dest);Require_Resources(source);Stage stage;stage.Copy_Text(source.Text);Registration registration(&dest,true);
 auto* incoming=source.Texture;if(incoming)incoming->AddRef();if(dest.Texture)dest.Texture->Release();dest.Texture=incoming;
 stage.Move_Text(dest);dest.Font=source.Font;dest.Width=source.Width;dest.Height=source.Height;
 dest.Extra=source.Extra;dest.Expand=source.Expand;dest.Spacing=source.Spacing;
 registration.Commit(&dest,true,true);Notify_Text_Record_Rebuilt(&dest);return self;
}
void Set_Text_Record(void* self,const void* input,void* font,std::uint8_t extra,std::uint8_t expand,std::uint32_t outline) {
 auto& dest=*static_cast<Text_Record*>(self);Require_Resources(dest);
 Stage stage;stage.Copy_Text(*static_cast<const game_stl::WString*>(input));auto& v=stage.Value;
 v.Font=static_cast<Raster_Font*>(font);v.Width=dest.Width;v.Height=dest.Height;v.Extra=extra;v.Expand=expand;v.Outline=static_cast<std::int32_t>(outline);
 v.Justify=dest.Justify;v.Target=dest.Target;v.Spacing=dest.Spacing;const bool nonempty=v.Text.Size!=0;
 Registration registration(&dest,nonempty);
 if(nonempty)Rebuild_Text_Textures(&v);else if(v.Font)v.Height=v.Font->Height;
 Publish_Textures(dest,v);stage.Move_Text(dest);dest.Font=v.Font;dest.Width=v.Width;dest.Height=v.Height;
 dest.Extra=v.Extra;dest.Expand=v.Expand;dest.Outline=v.Outline;dest.Justify=v.Justify;dest.Target=v.Target;dest.Spacing=v.Spacing;
 registration.Commit(&dest,true,nonempty);Notify_Text_Record_Rebuilt(&dest);
}
std::uintptr_t Destroy_Text_Record(void* self) {
 auto& r=*static_cast<Text_Record*>(self);Require_Resources(r);Remove_All(&r);
 if(r.Texture){r.Texture->Release();r.Texture=nullptr;}game_stl::Tidy(&r.Text);
 std::uintptr_t result=0;if(r.Shadow){result=r.Shadow->Release();r.Shadow=nullptr;}return result;
}
void Set_Text_Justification(void* self,std::uint32_t target) {
 auto& r=*static_cast<Text_Record*>(self);
 if(!r.Text.Size || !r.Font){r.Justify=1;r.Target=static_cast<std::int32_t>(target);return;}
 Require_Resources(r);Text_Record stage=r;stage.Texture=stage.Shadow=nullptr;stage.Justify=1;stage.Target=static_cast<std::int32_t>(target);
 try{Rebuild_Text_Textures(&stage);}catch(...){if(stage.Texture)stage.Texture->Release();if(stage.Shadow)stage.Shadow->Release();throw;}
 if(stage.Texture)Publish_Textures(r,stage);r.Width=stage.Width;r.Height=stage.Height;r.Justify=stage.Justify;r.Target=stage.Target;r.Spacing=stage.Spacing;Notify_Text_Record_Rebuilt(&r);
}
void Resize_Display_Text() {
 if(!engine::graphics::Is_Render_Thread())throw std::logic_error("Font resize requires renderer thread");
 Require_Text_Record_Observer_Mutation();
 std::uint32_t width=0,height=0;leaf::Get_Render_Dimensions_LL(&width,&height,nullptr);
 if(!width || !height || height>INT_MAX)return;
 // Dialog styles and cached records borrow stable font addresses. Stage the
 // GDI faces and GPU textures before replacing anything at those addresses.
 struct Face {
  Raster_Font Value{};
  Face(){Construct_Raster_Font(&Value);}
  ~Face(){Destroy_Raster_Font(&Value);}
  Face(const Face&)=delete;
 };
 std::map<Raster_Font*,Face> faces;
 const auto* head=Cached_Font_Head();
 for(auto* node=head->Next;node!=head;node=node->Next){
  auto* old=node->Font;
  if(node->Pixels || old->Render_Height==static_cast<int>(height))continue;
  auto& fresh=faces[old].Value;
  if(!Load_Windows_Font(&fresh,old->Category,&node->Name,node->Height,node->Bold,node->Italic,0,node->Stretch))
   throw std::runtime_error("Unable to resize cached font");
  fresh.Tracking=old->Tracking;
 }
 if(faces.empty())return;
 struct Pending {
  Text_Record* Original=nullptr;
  Text_Record Value{};
  ~Pending(){if(Value.Texture)Value.Texture->Release();if(Value.Shadow)Value.Shadow->Release();}
  Pending()=default;
  Pending(const Pending&)=delete;
 };
 auto& records=Text_Records();
 std::vector<Pending> pending(records.Count());
 for(int i=0;i<records.Count();++i){
  auto* record=records[i];if(!record || !record->Text.Size)continue;
  auto found=faces.find(record->Font);if(found==faces.end())continue;
  auto& entry=pending[i];entry.Original=record;
  auto& staged=entry.Value;staged=*record;staged.Texture=staged.Shadow=nullptr;
  staged.Font=&found->second.Value;
  if(staged.Justify && staged.Target>0 && record->Font->Render_Height>0)
   staged.Target=MulDiv(staged.Target,static_cast<int>(height),record->Font->Render_Height);
  Rebuild_Text_Textures(&staged);
 }
 for(auto& [font,face]:faces)std::swap(*font,face.Value);
 for(auto& entry:pending)if(entry.Original && entry.Value.Texture){
  auto& dest=*entry.Original;auto& staged=entry.Value;
  Publish_Textures(dest,staged);
  dest.Width=staged.Width;dest.Height=staged.Height;dest.Justify=staged.Justify;
  dest.Target=staged.Target;dest.Spacing=staged.Spacing;
  Notify_Text_Record_Rebuilt(&dest);
 }
}
void Refresh_Text_Records() {
 // Reread both count and array after each rebuild, matching the production walker.
 for(int i=0;i<Text_Records().Count();++i)if(auto* r=Text_Records()[i])Rebuild_Text_Textures(r);
}
std::int32_t Clear_Heap_Text_Records() {
 auto& records=Text_Records();for(int i=0;i<records.Count();++i)if(records[i])Require_Resources(*records[i]);
 while(records.Count()){auto* record=records[0];if(!record){Remove_All(nullptr);continue;}Destroy_Text_Record(record);game_stl::Game_Delete(record,sizeof(Text_Record));}return 0;
}
void Finalize_Text_Registry(){Text_Records().Clear();}
namespace {
void Initialize_Registry(){(void)Text_Records();}
}
REIMPL_REPLACE(0x140016e50,Initialize_Registry);
REIMPL_REPLACE(0x1407ee860,Finalize_Text_Registry);
}
