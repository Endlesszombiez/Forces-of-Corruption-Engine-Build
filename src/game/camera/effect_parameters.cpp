#include "effect_parameters.hpp"
#include "game/render/ref_count.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_ach/leaf_api_ach.hpp"
#include "game/leaf/leaf_ack/leaf_api_ack.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_acj/leaf_api_acj.hpp"
#include "game/leaf/leaf_acl/leaf_api_acl.hpp"
#include <array>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
namespace folded {std::uint32_t Return_Zero();std::uint32_t Return_4();}
extern "C" int __cdecl _purecall();
namespace engine::camera {
void* Delete_Parameter_Base(void*,std::uint32_t);
void* Delete_String_Parameter(void*,std::uint32_t);
void* Delete_Ranged_Parameter(void*,std::uint32_t);
void* Delete_Parameter_Vector_Base(void*,std::uint32_t);
void* Delete_Parameter_Reference_Vector(void*,std::uint32_t);
void* Delete_Camera_Effect_Base(void*,std::uint32_t);
void* Delete_Camera_Effect(void*,std::uint32_t);
namespace {
std::uint32_t Add(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::AddRef();}
std::uint32_t Release(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::Release();}
void Destroy(void* p){static_cast<RefCountClass*>(p)->RefCountClass::Destroy();}
std::uint32_t Zero(void*){return folded::Return_Zero();}
std::uint32_t One(void*){return tiny::Return_Constant<1>();}
std::uint32_t Four(void*){return folded::Return_4();}
std::uint32_t Five(void*){return tiny::Return_Constant<5>();}
std::uint32_t Pure_Type(void*){return static_cast<std::uint32_t>(_purecall());}
void Pure_Update(void*,float,const float*){_purecall();}
void Pure_Init(void*){_purecall();}
#define F(fn) reinterpret_cast<void*>(&fn)
std::array<void*,6> parameter_base{F(Add),F(Release),F(Delete_Parameter_Base),F(Destroy),F(leaf::Print_Parameter_KF),F(Pure_Type)};
std::array<void*,6> parameter_string{F(Add),F(Release),F(Delete_String_Parameter),F(Destroy),F(leaf::Print_Parameter_KF),F(Five)};
std::array<void*,6> parameter_ranged{F(Add),F(Release),F(Delete_Ranged_Parameter),F(Destroy),F(leaf::Print_Parameter_KF),F(Four)};
std::array<void*,7> effect_base{F(Add),F(Release),F(Delete_Camera_Effect_Base),F(Destroy),F(Pure_Update),F(Pure_Type),F(Pure_Init)};
std::array<void*,7> effect_shake{F(Add),F(Release),F(Delete_Camera_Effect),F(Destroy),F(leaf::Update_Noise_Offset_ACJ),F(Zero),F(leaf::Initialize_Camera_Shake_Parameters_ACK)};
std::array<void*,7> effect_spiral{F(Add),F(Release),F(Delete_Camera_Effect),F(Destroy),F(leaf::CameraAnimeSpiralEffect_Update_ACL),F(One),F(leaf::Initialize_Camera_Spiral_Parameters_ACK)};
std::array<void*,4> tracker{F(Add),F(Release),F(leaf::Destroy_Camera_Effect_Tracker_KF),F(Destroy)};
std::array<void*,1> vector_base{F(Delete_Parameter_Vector_Base)},vector_references{F(Delete_Parameter_Reference_Vector)};
#undef F
void* Delete_Parameter(void* p,std::uint32_t flags,std::uint64_t bytes){Install_Reference_Base(p);if(flags&1)foundation::Deallocate_Sized(p,bytes);return p;}
void* Delete_Effect(void* p,std::uint32_t flags,std::uint64_t bytes){
 *static_cast<void***>(p)=effect_base.data();
 leaf::Destroy_Parameter_Vector_ACH(static_cast<unsigned char*>(p)+0x10);
 Install_Reference_Base(p);if(flags&1)foundation::Deallocate_Sized(p,bytes);return p;
}
}
void** Parameter_Table(Parameter_Kind kind) noexcept{return kind==Parameter_Kind::String?parameter_string.data():kind==Parameter_Kind::Ranged?parameter_ranged.data():parameter_base.data();}
void** Camera_Effect_Table(Camera_Effect_Kind kind) noexcept{return kind==Camera_Effect_Kind::Shake?effect_shake.data():kind==Camera_Effect_Kind::Spiral?effect_spiral.data():effect_base.data();}
void** Parameter_Vector_Table(bool references) noexcept{return references?vector_references.data():vector_base.data();}
void** Camera_Tracker_Table() noexcept{return tracker.data();}
void Install_Reference_Base(void* p) noexcept{RefCountClass base;std::memcpy(p,&base,sizeof(void*));}
void Destroy_Parameter_Vector_Base(void* p){*static_cast<void***>(p)=vector_base.data();foundation::Free_Dynamic_Vector_Storage(static_cast<foundation::AnyDynamicVector*>(p),nullptr);}
void* Delete_Parameter_Vector_Base(void* p,std::uint32_t flags){Destroy_Parameter_Vector_Base(p);if(flags&1)foundation::Deallocate_Sized(p,0x18);return p;}
void* Delete_Parameter_Reference_Vector(void* p,std::uint32_t flags){*static_cast<void***>(p)=vector_references.data();leaf::DynamicVectorRefClass_Clear_OY(p);Destroy_Parameter_Vector_Base(p);if(flags&1)foundation::Deallocate_Sized(p,0x18);return p;}
void* Delete_Parameter_Base(void* p,std::uint32_t flags){return Delete_Parameter(p,flags,0x20);}
void* Delete_Ranged_Parameter(void* p,std::uint32_t flags){return Delete_Parameter(p,flags,0x30);}
void* Delete_String_Parameter(void* p,std::uint32_t flags){game_stl::Tidy(reinterpret_cast<game_stl::String*>(static_cast<unsigned char*>(p)+0x20));return Delete_Parameter(p,flags,0x40);}
void* Delete_Camera_Effect_Base(void* p,std::uint32_t flags){return Delete_Effect(p,flags,0x38);}
void* Delete_Camera_Effect(void* p,std::uint32_t flags){return Delete_Effect(p,flags,0x58);}
void* Parameter_At(void* p,std::int32_t index){return statics::Pointer_Element_Or_Null<8>(static_cast<const std::uint8_t*>(p),index);}
const char* Camera_Parameter_Literal(std::uintptr_t address){
 switch(address){
 case 0x140851640:return "Name";
 case 0x1408fee60:return "Camera Shake Effect";
 case 0x1408fee78:return "Camera Shake Effect Name";
 case 0x1408fefd8:return "Camera Anime Spiral Effect";
 case 0x1408feff8:return "Camera Animale Spiral Effect Name";
 case 0x14085c388:return "EaseOut";
 case 0x1408fee98:return "0 to 1.0, when to end effect, 0 means at end";
 case 0x14085c380:return "EaseIn";
 case 0x1408feec8:return "0 to 1.0, when to start effect, 0 means at start";
 case 0x14085c350:return "XAmplitude";
 case 0x1408fef00:return "Amplitude of noise in the X direction";
 case 0x14085c360:return "YAmplitude";
 case 0x1408fef28:return "Amplitude of noise in the Y direction";
 case 0x140875bd8:return "ZAmplitude";
 case 0x1408ff020:return "Amplitude of noise in the Z direction";
 case 0x14085c330:return "Frequency";
 case 0x1408fef50:return "Frequency of noise";
 case 0x14085c340:return "NoiseOffset";
 case 0x1408fef68:return "Offset into noise space";
 case 0x14085c370:return "RollAmplitude";
 case 0x1408fef80:return "Amount of roll noise";
 default:throw std::logic_error("Unknown camera parameter literal identity");
 }
}
}
REIMPL_REPLACE(0x1407d6620,engine::camera::Destroy_Parameter_Vector_Base);
REIMPL_REPLACE(0x1407d6690,engine::camera::Delete_Parameter_Vector_Base);
REIMPL_REPLACE(0x1407d66d0,engine::camera::Delete_Parameter_Reference_Vector);
REIMPL_REPLACE(0x1407d8d50,engine::camera::Delete_Parameter_Base);
REIMPL_REPLACE(0x1407d90f0,engine::camera::Delete_Ranged_Parameter);
REIMPL_REPLACE(0x1407d9130,engine::camera::Delete_String_Parameter);
REIMPL_REPLACE(0x1407d91c0,engine::camera::Delete_Camera_Effect);
REIMPL_REPLACE(0x1407d9210,engine::camera::Delete_Camera_Effect_Base);
