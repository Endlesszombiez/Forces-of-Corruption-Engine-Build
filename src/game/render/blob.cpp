#include "game/render/render_task.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "core/hook.hpp"
#include <stdexcept>
#include "game/render/blob.hpp"
#include "game/render/renderable.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_lp/leaf_api_lp.hpp"
#include "game/leaf/leaf_qy/leaf_api_qy.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include <array>
#include <algorithm>
namespace leaf_dw {void alBlob_Fill_Extent_Record(void*,void*);}
namespace engine::graphics {
namespace {
game_stl::Vector<void*> Queue;
Blob_Render_State State;
const char* Name(void*) {return "Space_Selection_Blob";}
void* Delete_Member(void* p,unsigned flags){return leaf::alBlob_Delete_LP(static_cast<unsigned char*>(p)-0x10,flags);}
void* Delete_Cull(void* p,unsigned flags){return leaf::alBlob_Delete_LP(static_cast<unsigned char*>(p)-0x20,flags);}
}
void* Blob_Queue_Storage() noexcept {return &Queue;}
Blob_Render_State& Blob_State() noexcept {return State;}
void Resize_Blob_Buckets(int count){
    if(count<0)throw std::length_error("Negative blob material count");
    if(count==State.Bucket_Count&&State.Buckets)return;
    auto* replacement=count?static_cast<game_stl::Vector<void*>*>(foundation::Allocate(std::size_t(count)*24)):nullptr;
    for(int i=0;i<count;++i)replacement[i]={};
    auto* old=static_cast<game_stl::Vector<void*>*>(State.Buckets);
    for(int i=0;i<State.Bucket_Count;++i)if(old[i].First)game_stl::Free_Storage(&old[i]);
    if(old)foundation::Deallocate_Sized(old,std::size_t(State.Bucket_Count)*24);
    State.Buckets=replacement;State.Bucket_Count=count;
}
void Clear_Blob_Queue() noexcept {if(Queue.First)game_stl::Free_Storage(&Queue);Queue={};Resize_Blob_Buckets(0);State.Task=nullptr;State.First_Vertex=-1;}
const void* Blob_Flush_Task_Identity() noexcept {static const Render_Task_Type type{0,static_cast<const Render_Task_Type*>(Render_Task_Identity())};return &type;}
void Install_Blob_Flush_Task_Table(void* object) noexcept {
    static void* const table[]={reinterpret_cast<void*>(Delete_Render_Task_88),reinterpret_cast<void*>(Blob_Flush_Task_Identity),reinterpret_cast<void*>(leaf::Flush_Selected_Render_Buffer_US),reinterpret_cast<void*>(leaf::Flush_Quads_And_Set_Count_UC)};
    static_cast<Render_Task*>(object)->VTable=const_cast<void**>(table);
}
void Install_Blob_Tables(void* object){
    static auto primary=[] {std::array<void*,18> t;std::copy_n(Base_Renderable_Table(),18,t.begin());
        t[2]=reinterpret_cast<void*>(&leaf::alBlob_Delete_LP);
        t[5]=reinterpret_cast<void*>(&leaf::alBlob_Clone_QY);
        t[6]=reinterpret_cast<void*>(&Name);
        t[8]=reinterpret_cast<void*>(&leaf::Queue_Visible_Blob_TK);
        t[10]=reinterpret_cast<void*>(&leaf_dw::alBlob_Fill_Extent_Record);return t;}();
    static void* member[]={reinterpret_cast<void*>(&Delete_Member)};
    static void* cull[]={reinterpret_cast<void*>(&Delete_Cull),Base_Renderable_Cull_Table()[1]};
    auto* p=static_cast<unsigned char*>(object);
    *reinterpret_cast<void***>(p)=primary.data();
    *reinterpret_cast<void***>(p+0x10)=member;
    *reinterpret_cast<void***>(p+0x20)=cull;
}
}

REIMPL_REPLACE(0x14013b7f0,engine::graphics::Blob_Flush_Task_Identity);
