#include <cmath>
#include "game/camera/tactical_runtime.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
namespace leaf {
namespace {
// Original names unknown. Partial layouts include exactly the observed fields.
struct StreamCB { std::uint8_t Pad00[8]; void* Handle; std::uint8_t Pad10[0x19]; std::uint8_t Paused; };
struct StreamNodeCB { StreamNodeCB* Next; StreamNodeCB* Previous; StreamCB* Stream; };
struct AudioCB { void* Driver; std::uint8_t Enabled; std::uint8_t Pad09[3]; std::int32_t PauseDepth; std::uint8_t Pad10[8]; StreamNodeCB* Head; std::uint64_t Count; };
static_assert(offsetof(StreamCB,Paused)==0x29 && offsetof(AudioCB,Head)==0x18 && offsetof(AudioCB,PauseDepth)==0xc);
struct PointerOwnerCB { std::uint8_t Pad00[0x1c0]; DynamicVectorClass<void*> Pointers; };
static_assert(offsetof(PointerOwnerCB,Pointers)==0x1c0);
struct NameOwnerCB { std::uint8_t Pad00[0x124]; std::uint32_t Id; std::string Name; };
static_assert(offsetof(NameOwnerCB,Name)==0x128);
struct LimitCB { float Default,Minimum,Maximum; };
struct CameraLimitsCB { LimitCB Zoom; std::uint8_t Pad0c[0x10]; LimitCB Pitch; std::uint8_t Pad28[4]; LimitCB Yaw; std::uint8_t Pad38[8]; LimitCB Distance; };
static_assert(offsetof(CameraLimitsCB,Pitch)==0x1c && offsetof(CameraLimitsCB,Yaw)==0x2c && offsetof(CameraLimitsCB,Distance)==0x40);
struct CameraCB { std::uint8_t Pad00[0x10]; float Zoom,Pitch; std::uint8_t Pad18[0x18]; float Distance,DistanceTarget,DistanceVelocity; std::uint8_t Pad3c[8]; float Yaw,YawTarget,YawVelocity; std::uint8_t Pad50[0xbe]; std::uint8_t Custom; std::uint8_t Pad10f[0x39]; CameraLimitsCB* Limits; };
static_assert(offsetof(CameraCB,Custom)==0x10e && offsetof(CameraCB,Limits)==0x148 && offsetof(CameraCB,Yaw)==0x44 && offsetof(CameraCB,Distance)==0x30);
float Clamp_CB(float value,const LimitCB& limit){if(limit.Minimum>value)return limit.Minimum;return limit.Maximum<value?limit.Maximum:value;}
struct ComponentTypeCB { std::uint8_t Pad00[0x3e4]; std::uint8_t Flags; };
struct ProgressFrameCB { std::uint8_t Pad00[0x14]; float Width; std::uint8_t Pad18[0x18]; float Scale; std::uint8_t Pad34[0x1c]; };
static_assert(sizeof(ProgressFrameCB)==0x50 && offsetof(ProgressFrameCB,Scale)==0x30);
struct ProgressCB { std::uint8_t Pad00[0x80]; ComponentTypeCB* Type; std::uint8_t Pad88[0x58]; ProgressFrameCB* Frames; std::uint8_t PadE8[0x1f4]; std::int32_t Frame,PreviousFrame,FrameCount; std::uint8_t Pad2e8[8]; float Progress,Offset,Width; };
static_assert(offsetof(ProgressCB,Frames)==0xe0 && offsetof(ProgressCB,Frame)==0x2dc && offsetof(ProgressCB,Progress)==0x2f0);
struct IdOwnerCB { std::uint8_t Pad00[0x6f]; bool HasIds; DynamicVectorClass<std::int32_t> Ids; };
static_assert(offsetof(IdOwnerCB,Ids)==0x70);
struct WideRecordCB { std::wstring Text0,Text20,Text40; std::uint64_t Value60,Value68; std::uint32_t Value70; std::wstring Text78,Text98; std::uint32_t ValuesB8[7]; std::wstring TextD8; std::uint32_t ValueF8,ValueFc; std::uint8_t Flag100,Flag101; };
static_assert(offsetof(WideRecordCB,Text78)==0x78 && offsetof(WideRecordCB,TextD8)==0xd8 && offsetof(WideRecordCB,Flag101)==0x101);
}

void Add_Unique_Pointer_1c0_CB(void* object,void* value){
    auto& vector=static_cast<PointerOwnerCB*>(object)->Pointers;
    for(int i=0;i<vector.ActiveCount;++i)if(vector.Vector[i]==value)return;
    const int capacity=vector.VectorMax;
    if(vector.ActiveCount>=capacity){const int growth=capacity/10<10?10:capacity/10;Resize_Pointer_Vector_BV(&vector,static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(growth),0,1);}
    vector.Vector[vector.ActiveCount]=value;++vector.ActiveCount;
}
REIMPL_REPLACE(0x14027f7c0,Add_Unique_Pointer_1c0_CB);
std::uint32_t Resolve_Changed_Name_CB(void* object,const std::string* name){
    auto* self=static_cast<NameOwnerCB*>(object);
    if(!name->empty() && self->Name!=*name){static_cast<bool>(leaf::Read_Configuration_UZ(object,name,std::uint8_t{0},std::uint8_t{1}));if(&self->Name!=name)self->Name=*name;}
    return self->Id;
}
REIMPL_REPLACE(0x1402c11a0,Resolve_Changed_Name_CB);
void Select_Camera_Limits_CB(void* object,std::uint8_t custom,std::uint8_t reset){
    auto* self=static_cast<CameraCB*>(object);self->Custom=custom;
    auto* limits=custom?self->Limits:engine::camera::Tactical_Settings_As<CameraLimitsCB>(engine::camera::Tactical_Kind::Unlocked);
    if(reset){self->Zoom=limits->Zoom.Default;self->Pitch=limits->Pitch.Default;self->Yaw=limits->Yaw.Default;self->YawTarget=self->Yaw;self->YawVelocity=0;self->Distance=limits->Distance.Default;self->DistanceTarget=self->Distance;self->DistanceVelocity=0;return;}
    self->Zoom=Clamp_CB(self->Zoom,limits->Zoom);self->Pitch=Clamp_CB(self->Pitch,limits->Pitch);
    self->Yaw=Clamp_CB(self->Yaw,limits->Yaw);self->YawTarget=self->Yaw;self->YawVelocity=0;
    self->Distance=Clamp_CB(self->Distance,limits->Distance);self->DistanceTarget=self->Distance;self->DistanceVelocity=0;
}
REIMPL_REPLACE(0x1402cee30,Select_Camera_Limits_CB);
void Set_Component_Progress_CB(void* object,float progress){
    auto* self=static_cast<ProgressCB*>(object);
    const float value=0.0f>progress?0.0f:(1.0f<progress?1.0f:progress);
    self->PreviousFrame=self->Frame;
    const auto last=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(self->FrameCount)-1);
    const float rounded=std::ceil(static_cast<float>(last)*value);
    const int frame=_mm_cvtt_ss2si(_mm_set_ss(rounded));self->Frame=frame;
    if(self->Type && (self->Type->Flags&0x20)){
        self->Progress=value;const float width=value*self->Width;
        self->Offset=((self->Width-width)*self->Frames[frame].Scale)/2.0f;self->Frames[frame].Width=width;
    }
}
REIMPL_REPLACE(0x140351a90,Set_Component_Progress_CB);
void Set_Id_Membership_CB(void* object,std::uint8_t add,std::int32_t id){
    if(id==-1)return;auto* self=static_cast<IdOwnerCB*>(object);auto& vector=self->Ids;
    int found=-1;if(vector.Vector)for(int i=0;i<vector.ActiveCount;++i)if(vector.Vector[i]==id){found=i;break;}
    if(add==1){if(found<0){const int capacity=vector.VectorMax;if(vector.ActiveCount>=capacity){const int growth=capacity/10<10?10:capacity/10;foundation::set_dword_vector_capacity(&vector,static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(growth),0,1);}vector.Vector[vector.ActiveCount]=id;++vector.ActiveCount;}}
    else if(found>=0)Erase_Dword_Vector_BP(&vector,found);
    self->HasIds=vector.ActiveCount>0;
}
REIMPL_REPLACE(0x140387d40,Set_Id_Membership_CB);
void* Assign_Wide_Record_CB(void* destination,const void* source){
    auto* dst=static_cast<WideRecordCB*>(destination);auto* src=static_cast<const WideRecordCB*>(source);
    dst->Text0=src->Text0;dst->Text20=src->Text20;dst->Text40=src->Text40;
    dst->Value60=src->Value60;dst->Value68=src->Value68;dst->Value70=src->Value70;
    dst->Text78=src->Text78;dst->Text98=src->Text98;
    for(int i=0;i<7;++i)dst->ValuesB8[i]=src->ValuesB8[i];
    dst->TextD8=src->TextD8;dst->ValueF8=src->ValueF8;dst->ValueFc=src->ValueFc;dst->Flag100=src->Flag100;dst->Flag101=src->Flag101;return destination;
}
REIMPL_REPLACE(0x14007b720,Assign_Wide_Record_CB);
}
