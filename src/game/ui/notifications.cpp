#include "game/ui/notifications.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/text/font_manager.hpp"
#include "game/render/draw_text.hpp"
#include "game/render/texture_rect.hpp"
#include "game/render/atlas_index.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_jb/leaf_api_jb.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_xv/leaf_api_xv.hpp"
#include "game/leaf/leaf_xu/leaf_api_xu.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "game/timing/clock.hpp"
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>
#include <memory>
#include <stdexcept>
namespace engine::ui {
namespace {
bool busy=false;
void retry_cleanup();
struct Guard{Guard(){if(busy)throw std::logic_error("Notification synchronous reentry");busy=true;try{retry_cleanup();}catch(...){busy=false;throw;}}~Guard(){busy=false;}};
Notification_Event_Callback chat=nullptr,speed=nullptr;
template<class F>F slot(void* p,std::size_t n){return reinterpret_cast<F>((*static_cast<void***>(p))[n]);}
void delete_primitive(void*& p){if(p){slot<void*(*)(void*,std::uint32_t)>(p,0)(p,1);p=nullptr;}}
void position(void* p,float x,float y){if(p)slot<void(*)(void*,float,float)>(p,2)(p,x,y);}
void tint(void* p,const float* color){if(p)slot<void(*)(void*,const float*)>(p,5)(p,color);}
void destroy_record(Notification_Record& r){delete_primitive(r.Text);delete_primitive(r.Icon);r.Callback=nullptr;r.Context=nullptr;}
std::uintptr_t clear(Notification_Owner& o){
    std::uintptr_t result=0;
    for(int i=0;i<o.Entries.ActiveCount;++i){destroy_record(o.Entries.Vector[i]);result=reinterpret_cast<std::uintptr_t>(o.Entries.Vector);}
    o.Entries.ActiveCount=0;return result;
}
void reset(Notification_Owner& o){clear(o);if(o.Font){text::Release_Font(text::Font_Manager(),o.Font);o.Font=nullptr;}if(o.Callbacks)chat=nullptr;}
void destroy(Notification_Owner& o){reset(o);foundation::free_dynamic_vector_storage(&o.Entries);game_stl::Tidy(&o.Name);}
void* delete_vector(void* self,std::uint32_t flags){foundation::free_dynamic_vector_storage(self);if(flags&1)foundation::Deallocate_Sized(self,sizeof(DynamicVectorClass<Notification_Record>));return self;}
void* vector_table[]={reinterpret_cast<void*>(&delete_vector)};
void construct(Notification_Owner& o)noexcept{
    o={};game_stl::Construct_Empty(&o.Name);o.Entries.VTable=vector_table;
    o.X=o.Y=o.PreviousX=o.PreviousY=std::bit_cast<float>(0x3c23d70au);
    // Recovered raw static bytes plus012120/012150 initializer stores.
    o.Interpolation=std::bit_cast<float>(0x3dcccccdu);o.SnapScale=std::bit_cast<float>(0x3b449ba6u);
    o.Duration=10000;o.Limit=24;
}
struct Storage;Storage* live=nullptr;
struct Storage{
    Notification_Owner Owners[2];
    Storage(){for(auto& o:Owners)construct(o);live=this;}
};
Storage& storage(){
    (void)text::Font_Manager();
    // Owner lifetime must outlast a failed final cleanup and the font manager.
    // Static backing has no destructor; failed borrowers remain valid for retry.
    alignas(Storage) static unsigned char bytes[sizeof(Storage)];
    static Storage* value=new(bytes) Storage;
    struct Finalizer{~Finalizer() noexcept{Shutdown_Notifications();}};
    static Finalizer finalizer;return *value;
}
std::size_t index(Notification_Kind k){switch(k){case Notification_Kind::Chat:return 0;case Notification_Kind::Status:return 1;}throw std::invalid_argument("Notification kind");}
struct Text{game_stl::String Value{};Text(){game_stl::Construct_Empty(&Value);}~Text(){game_stl::Tidy(&Value);}};
struct Free{void operator()(void* p)const noexcept{foundation::Deallocate(p);}};
struct Cleanup_Node {Notification_Record Value{};Cleanup_Node* Next=nullptr;};
Cleanup_Node* retired=nullptr;
void retry_cleanup(){
    while(retired){auto* node=retired;destroy_record(node->Value);retired=node->Next;node->~Cleanup_Node();foundation::Deallocate(node);}
}
struct Pending_Record {
    Cleanup_Node* Node;
    Notification_Record& Value;
    Pending_Record():Node(new(foundation::Allocate(sizeof(Cleanup_Node)))Cleanup_Node),Value(Node->Value){}
    ~Pending_Record() noexcept {
        try{destroy_record(Value);Node->~Cleanup_Node();foundation::Deallocate(Node);}
        catch(...){Node->Next=retired;retired=Node;}
    }
};
struct Pending_Vector{DynamicVectorClass<Notification_Record> Value{};~Pending_Vector(){foundation::free_dynamic_vector_storage(&Value);}};
void remove_first(Notification_Owner& o){
    destroy_record(o.Entries.Vector[0]);--o.Entries.ActiveCount;
    if(o.Entries.ActiveCount)std::memmove(o.Entries.Vector,o.Entries.Vector+1,std::size_t(o.Entries.ActiveCount)*sizeof(Notification_Record));
}
}
Notification_Owner* Notifications(Notification_Kind k){if(busy)throw std::logic_error("Notification synchronous reentry");return &storage().Owners[index(k)];}
Notification_Event_Callback& Chat_Notification_Callback()noexcept{return chat;}
Notification_Event_Callback& Speed_Notification_Callback()noexcept{return speed;}
void Initialize_Notifications(Notification_Kind k){Guard guard;auto& o=storage().Owners[index(k)];o.Interpolation=std::bit_cast<float>(0x3dcccccdu);o.SnapScale=std::bit_cast<float>(0x3b449ba6u);}
void Destroy_Notifications(Notification_Kind k){Guard guard;destroy(storage().Owners[index(k)]);}
bool Shutdown_Notifications() noexcept {
    if(!live)return true;
    try{Guard guard;for(auto& o:live->Owners)destroy(o);chat=speed=nullptr;return true;}catch(...){return false;}
}
void Retry_Notification_Cleanup(){Guard guard;}
std::size_t Pending_Notification_Cleanup() noexcept {std::size_t count=0;for(auto* p=retired;p;p=p->Next)++count;return count;}
void Clear_Notification_Scene_Borrowers(){if(!live)return;Guard guard;for(auto& o:live->Owners)clear(o);}
bool Release_Notification_Font_Borrowers(void* manager){
    if(!live)return true;
    bool hasFont=false;for(auto& o:live->Owners)hasFont=hasFont||o.Font!=nullptr;
    if(!hasFont||manager!=text::Font_Manager())return true;
    if(busy)return false;
    try{Guard guard;for(auto& o:live->Owners)reset(o);return true;}catch(...){return false;}
}
bool Notification_UI_Faded(){
    auto* bytes=static_cast<unsigned char*>(Command_Bar());
    std::int32_t mode,count;std::memcpy(&mode,bytes+0x211c,4);std::memcpy(&count,bytes+0x26a0,4);
    return mode==1?bytes[0x26a4]==0:static_cast<std::uint32_t>(mode)-2u<=1u&&count>0;
}
void Configure_Notifications(Notification_Owner& o,const std::uint32_t* position,const std::uint32_t* extent,std::uint8_t up,std::uint8_t fixed,std::uint8_t callbacks,const char* name,std::int32_t height){
    Guard guard;Text staged;
    const auto* defaults=config::Game_Constants_Field<game_stl::String,0x3f8>();
    leaf::Assign_String_TA(&staged.Value,name?name:defaults->c_str(),name?std::strlen(name):defaults->Size);
    const auto requested=height?height:*config::Game_Constants_Field<std::int32_t,0x418>();
    void* font=o.Font;
    if(!font)font=text::Acquire_Font(text::Font_Manager(),&staged.Value,requested,0,0,0,1.f);
    // Recovered reconfigure retains an existing raster even if name/height change.
    std::swap(o.Name,staged.Value);o.Height=requested;o.Font=font;
    std::memcpy(&o.X,position,8);std::memcpy(&o.PreviousX,extent,8);o.Upwards=up;o.Fixed=fixed;o.Callbacks=callbacks;
    if(callbacks){chat=&leaf::Display_Chat_Message_XV;speed=&leaf::Notify_Game_Speed_Changed_XU;}
}
void Set_Notification_Parameters(Notification_Owner& o,float a,float b,std::uint32_t duration,std::int32_t limit){Guard guard;o.Interpolation=a;o.SnapScale=b;o.Duration=duration;o.Limit=limit;}
std::uintptr_t Clear_Notifications(Notification_Owner& o){Guard guard;return clear(o);}
void* Reset_Notifications(Notification_Owner& o){Guard guard;reset(o);return reinterpret_cast<void*>(chat);}
void Destroy_Notification_Owner(Notification_Owner& o){Guard guard;destroy(o);}
void Append_Notification(Notification_Owner& o,const void* words,const float* color,const char* image,std::uint64_t callback,std::uint64_t context){
    Guard guard;
    if(o.Limit<=1)throw std::invalid_argument("Notification limit must exceed one");
    auto* scene=Primary_UI_Scene_Pointer();if(!scene)throw std::logic_error("Notification scene unavailable");
    Pending_Vector reserve;
    if(o.Entries.ActiveCount>=o.Entries.VectorMax){
        const auto cap=std::int64_t(o.Entries.VectorMax)+(std::max)(o.Entries.VectorMax/10,10);
        if(cap>INT_MAX)throw std::length_error("Notification vector");
        reserve.Value.IsAllocated=o.Entries.IsAllocated;
        foundation::resize_trivial_vector(&reserve.Value,static_cast<std::uint32_t>(cap),false,false);
    }
    const auto surviving=(std::min)(o.Entries.ActiveCount,o.Limit-2);
    const float height=leaf::Field_Over_Probe_Ratio(o.Font,0,1);
    float x=o.X,y=o.Upwards?o.Y-static_cast<float>(surviving)*height:o.Y+static_cast<float>(surviving)*height;
    if(o.Fixed){x=o.PreviousX;y=o.PreviousY;}
    Pending_Record pending;auto& r=pending.Value;r.X=x;r.Y=y;
    r.Expiry=o.Duration-timing::Clock_Origin()+timing::Clock_Ticks();
    float copied[4];std::memcpy(copied,color,16);if(o.Fixed)copied[3]=0;
    std::unique_ptr<void,Free> raw(foundation::Allocate(sizeof(graphics::Draw_Text)));
    graphics::Construct_Draw_Text_Positioned(raw.get(),words,x,y,copied,o.Font,0,1);r.Text=raw.release();
    if(image){
        r.Width=r.Height=height;r.IconX=x-height*1.2f;r.IconY=y;
        const auto* filename=std::strcmp(image,"i_button_temporary.tga")?image:"i_attention00.tga";
        std::uint32_t left=0,top=0,w=0,h=0;
        if(atlas::Find(&atlas::Command_Bar(),filename,&left,&top,&w,&h)){
            if(auto* texture=atlas::Command_Bar_Texture()){
                std::unique_ptr<void,Free> memory(foundation::Allocate(sizeof(graphics::Texture_Rect)));
                graphics::Construct_Texture_Rect_Resource(memory.get(),r.IconX,y,height,height,texture);r.Icon=memory.release();
                graphics::Set_Texture_Rect_Pixels(r.Icon,left,top,w,h);
                if(Notification_UI_Faded()){const float transparent[]{1,1,1,0};tint(r.Icon,transparent);}
                r.Callback=reinterpret_cast<Notification_Click_Callback>(callback);r.Context=reinterpret_cast<void*>(context);
            }
        }
    }
    Append_UI_Primitive(scene,r.Text);if(r.Icon)Append_UI_Primitive(scene,r.Icon);
    const bool evict=o.Entries.ActiveCount>=o.Limit-1;
    while(o.Entries.ActiveCount>=o.Limit-1)remove_first(o);
    if(evict)for(int i=0;i<o.Entries.ActiveCount;++i){const auto py=o.Upwards?o.Y-static_cast<float>(i)*height:o.Y+static_cast<float>(i)*height;position(o.Entries.Vector[i].Text,o.X,py);}
    if(reserve.Value.Vector){
        if(o.Entries.ActiveCount)std::memcpy(reserve.Value.Vector,o.Entries.Vector,std::size_t(o.Entries.ActiveCount)*sizeof(Notification_Record));
        reserve.Value.ActiveCount=o.Entries.ActiveCount;std::swap(reserve.Value,o.Entries);
    }
    o.Entries.Vector[o.Entries.ActiveCount++]=r;r.Text=r.Icon=nullptr;
    // Campaign history remains its own shared owner; accepted queue records remain
    // owned if the existing campaign log path throws after this publication.
    leaf::Append_Cycle_Log_UV(words,color);
}
void Update_Notifications(Notification_Owner& o,std::uint32_t now){
    Guard guard;
    while(o.Entries.ActiveCount&&now>=o.Entries.Vector[0].Expiry)remove_first(o);
    float color[]{1,1,1,1};
    for(int i=0;i<o.Entries.ActiveCount;++i){
        auto& r=o.Entries.Vector[i];const auto height=leaf::Field_Over_Probe_Ratio(o.Font,0,1);
        const float targetX=o.X,targetY=o.Upwards?o.Y-static_cast<float>(i)*height:o.Y+static_cast<float>(i)*height;
        float x=targetX,y=targetY;
        if((r.X!=targetX||r.Y!=targetY)&&(targetX!=o.PreviousX||o.Y!=o.PreviousY)){
            x=r.X;y=r.Y;bool moveX=true,moveY=true;
            if(o.Interpolation*o.SnapScale>std::fabs(x-targetX)){x=targetX;moveX=false;}
            if(o.Interpolation*o.SnapScale>std::fabs(y-targetY)){y=targetY;moveY=false;}
            if(moveX||moveY){y=(targetY-r.Y)*o.Interpolation+r.Y;x=(targetX-r.X)*o.Interpolation+r.X;}
        }
        if(x!=targetX||y!=targetY||x!=r.X||y!=r.Y){
            position(r.Text,x,y);
            if(o.Fixed){const auto distance=std::fabs(o.Y-o.PreviousY);if(distance!=0){
                const auto alpha=std::fabs(o.PreviousY-y)/distance;
                std::memcpy(color,static_cast<graphics::Draw_Primitive*>(r.Text)->Color,16);color[3]=.3f>alpha?.3f:alpha;
                if(Notification_UI_Faded())color[3]=0;tint(r.Text,color);
            }}
        }
        r.X=x;r.Y=y;
        if(r.Icon){r.IconX=r.X-r.Height*1.2f;r.IconY=r.Y;position(r.Icon,r.IconX,r.IconY);
            float iconColor[4];std::memcpy(iconColor,static_cast<graphics::Draw_Primitive*>(r.Icon)->Color,16);iconColor[3]=color[3];
            if(Notification_UI_Faded())iconColor[3]=0;tint(r.Icon,iconColor);
        }
    }
}
bool Click_Notification(Notification_Owner& o,std::int32_t event,const float* point){
    Notification_Click_Callback callback=nullptr;void* context=nullptr;float x=0,y=0;
    {Guard guard;std::uint32_t width=0,height=0;leaf::Get_Render_Dimensions_LL(&width,&height,nullptr);
    x=point[0]/static_cast<float>(width);y=point[1]/static_cast<float>(height);
    if(event==0)for(int i=0;i<o.Entries.ActiveCount;++i){const auto& r=o.Entries.Vector[i];
        if(r.Icon&&x>r.IconX&&x<r.IconX+r.Width&&y>r.IconY&&y<r.IconY+r.Height&&r.Callback){callback=r.Callback;context=r.Context;break;}
    }}
    // The callback may clear/reconfigure the owner. Copy everything and return
    // immediately without retaining a reference into its vector.
    if(callback){callback(context,x,y);return true;}return false;
}
}
