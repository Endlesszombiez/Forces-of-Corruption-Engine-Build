#include "plane_dispatch.hpp"
#include "game/leaf/leaf_acm/leaf_api_acm.hpp"
#include "game/leaf/leaf_acl/leaf_api_acl.hpp"
#include "game/leaf/leaf_acj/leaf_api_acj.hpp"
#include "game/leaf/leaf_ach/leaf_api_ach.hpp"
#include "game/leaf/leaf_kh/leaf_api_kh.hpp"
#include <algorithm>
#include <array>
namespace engine::graphics {
const Renderable_Type* Plane_Type() noexcept {static const Renderable_Type type{0,Base_Renderable_Type()};return &type;}
const char* Plane_Name() noexcept {return "alRenderablePlane";}
void** Plane_Table() {
    static auto table=[] {std::array<void*,18> t;std::copy_n(Base_Renderable_Table(),18,t.begin());
        t[2]=reinterpret_cast<void*>(&leaf::Delete_Renderable_Plane_ACM);
        t[4]=reinterpret_cast<void*>(&leaf::alRenderablePlane_Get_Type_ACL);
        t[5]=reinterpret_cast<void*>(&leaf::Clone_Renderable_Plane_ACM);
        t[6]=reinterpret_cast<void*>(&leaf::alRenderablePlane_Name_ACH);
        t[8]=reinterpret_cast<void*>(&leaf::alRenderablePlane_Queue_Render_ACL);
        t[9]=reinterpret_cast<void*>(&leaf::Render_Clipped_Plane_ACJ);
        t[10]=reinterpret_cast<void*>(&leaf::Reset_Sentinel_Bounds);
        t[16]=reinterpret_cast<void*>(&leaf::alRenderablePlane_False_ACH);
        return t;}();return table.data();
}
void** Plane_Member_Table(){static void* t[]={reinterpret_cast<void*>(&leaf::Delete_Renderable_Plane_Links_ACM)};return t;}
void** Plane_Cull_Table(){static void* t[]={reinterpret_cast<void*>(&leaf::Delete_Renderable_Plane_Cull_ACM),Base_Renderable_Cull_Table()[1]};return t;}
void Install_Plane_Tables(void* p) noexcept {
    auto* bytes=static_cast<unsigned char*>(p);
    *reinterpret_cast<void***>(bytes)=Plane_Table();
    *reinterpret_cast<void***>(bytes+0x10)=Plane_Member_Table();
    *reinterpret_cast<void***>(bytes+0x20)=Plane_Cull_Table();
}
}
