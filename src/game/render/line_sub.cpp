#include "line_sub.hpp"
#include "game/leaf/leaf_lp/leaf_api_lp.hpp"
#include "game/leaf/leaf_me/leaf_api_me.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_lg/leaf_api_lg.hpp"
#include "game/leaf/leaf_qu/leaf_api_qu.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include <algorithm>
#include <array>
#include <exception>
namespace engine::graphics {
namespace {
const Renderable_Type* Type(void*){return Line_Sub_Type();}
const char* Name(void*){return Line_Sub_Name();}
struct Pending {Pending* Next;void* Line;};
Pending* pending=nullptr;
template<class T>T& At(void* p,std::size_t o){return *reinterpret_cast<T*>(static_cast<char*>(p)+o);}
}
const Renderable_Type* Line_Sub_Type() noexcept {static const Renderable_Type type{0,Base_Renderable_Type()};return &type;}
const char* Line_Sub_Name() noexcept{return "LineSubClass";}
void* Delete_Line_Sub_Member(void* p,std::uint32_t f){return leaf::LineSubClass_Delete_RH(static_cast<char*>(p)-0x10,f);}
void* Delete_Line_Sub_Cull(void* p,std::uint32_t f){return leaf::LineSubClass_Delete_RH(static_cast<char*>(p)-0x20,f);}
void** Line_Sub_Table(){
 static auto table=[] {std::array<void*,18> t;std::copy_n(Base_Renderable_Table(),18,t.begin());
 t[2]=reinterpret_cast<void*>(&leaf::LineSubClass_Delete_RH);t[4]=reinterpret_cast<void*>(&Type);
 t[5]=reinterpret_cast<void*>(&leaf::Clone_Line_SQ);t[6]=reinterpret_cast<void*>(&Name);
 t[8]=reinterpret_cast<void*>(&leaf::Create_Simple_Render_Task_QU);t[9]=reinterpret_cast<void*>(&leaf::Draw_Colored_Quads_SZ);
 t[10]=reinterpret_cast<void*>(&leaf::LineSubClass_Get_Bounds);return t;}();return table.data();
}
void** Line_Sub_Member_Table(){static void* t[]={reinterpret_cast<void*>(&Delete_Line_Sub_Member)};return t;}
void** Line_Sub_Cull_Table(){static void* t[]={reinterpret_cast<void*>(&Delete_Line_Sub_Cull),Base_Renderable_Cull_Table()[1]};return t;}
void Install_Line_Sub_Tables(void* p) noexcept{At<void**>(p,0)=Line_Sub_Table();At<void**>(p,0x10)=Line_Sub_Member_Table();At<void**>(p,0x20)=Line_Sub_Cull_Table();}
namespace {
const Renderable_Type* Waypoint_Type(void*) {
    static const Renderable_Type type{0,Base_Renderable_Type()};
    return &type;
}
const char* Waypoint_Name(void*) {return "WaypointLineSubClass";}
void* Delete_Waypoint_Member(void* p,std::uint32_t flags) {
    return leaf::WaypointLineSubClass_Delete_ME(static_cast<char*>(p)-0x10,flags);
}
void* Delete_Waypoint_Cull(void* p,std::uint32_t flags) {
    return leaf::WaypointLineSubClass_Delete_ME(static_cast<char*>(p)-0x20,flags);
}
}
// WaypointLineSubClass tables at 140869b80, 140869c18 and 140869c28.
// The waypoint owns a texture and a vector of points, unlike LineSubClass.
void Install_Waypoint_Line_Tables(void* p) noexcept {
    static auto primary=[] {
        std::array<void*,18> t;
        std::copy_n(Base_Renderable_Table(),t.size(),t.begin());
        t[2]=reinterpret_cast<void*>(&leaf::WaypointLineSubClass_Delete_ME);
        t[4]=reinterpret_cast<void*>(&Waypoint_Type);
        t[5]=reinterpret_cast<void*>(&leaf::Copy_Line_Effect_TX);
        t[6]=reinterpret_cast<void*>(&Waypoint_Name);
        t[8]=reinterpret_cast<void*>(&leaf::Create_Simple_Render_Task_QU);
        t[9]=reinterpret_cast<void*>(&leaf::Draw_Polyline_SZ);
        t[10]=reinterpret_cast<void*>(&leaf::WaypointLineSubClass_Get_Bounds_LP);
        return t;
    }();
    static void* member[]={reinterpret_cast<void*>(&Delete_Waypoint_Member)};
    static void* cull[]={reinterpret_cast<void*>(&Delete_Waypoint_Cull),Base_Renderable_Cull_Table()[1]};
    At<void**>(p,0)=primary.data();
    At<void**>(p,0x10)=member;
    At<void**>(p,0x20)=cull;
}
void Drain_Pending_Line_Clones(){while(pending){auto* p=pending;if(p->Line)leaf::LineSubClass_Delete_RH(p->Line,1);pending=p->Next;foundation::Deallocate_Sized(p,sizeof(Pending));}}
std::size_t Pending_Line_Clones() noexcept{std::size_t n=0;for(auto* p=pending;p;p=p->Next)++n;return n;}
void* Clone_Line_Sub(void* source){
 Drain_Pending_Line_Clones();
 auto* owner=static_cast<Pending*>(foundation::Allocate(sizeof(Pending)));*owner={pending,nullptr};pending=owner;
 try {
  owner->Line=foundation::Allocate(0x990);leaf::Construct_Line_Sub_NB(owner->Line,At<std::uint32_t>(source,0x968));
  leaf::Create_Line_SI(owner->Line,static_cast<float*>(static_cast<void*>(static_cast<char*>(source)+0xcc)),static_cast<float*>(static_cast<void*>(static_cast<char*>(source)+0xd8)),static_cast<char*>(source)+0x148,static_cast<char*>(source)+0x124,At<float>(source,0xc8),static_cast<char*>(source)+0x548,At<std::uint32_t>(source,0x98c));
 } catch(...) {auto failure=std::current_exception();Drain_Pending_Line_Clones();std::rethrow_exception(failure);}
 auto* result=owner->Line;owner->Line=nullptr;Drain_Pending_Line_Clones();return result;
}
}
