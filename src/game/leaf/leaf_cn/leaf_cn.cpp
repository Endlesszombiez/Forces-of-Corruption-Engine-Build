#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/foundation/byte_memory.hpp"
#include "leaf_api_cn.hpp"
#include "core/hook.hpp"
#include "game/anim/animation_math.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/io/dynamic_vector.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <string>
#include <windows.h>

namespace {
struct SaveRecord {
    std::uint8_t Unknown00[8]; std::wstring Name;
    std::uint8_t Unknown28[0x20];
    std::uint16_t Year, Month, DayOfWeek, Day, Hour, Minute, Second;
    std::uint8_t Unknown56[0x1a];
};
static_assert(sizeof(SaveRecord)==0x70);
static_assert(offsetof(SaveRecord,Name)==8);
static_assert(offsetof(SaveRecord,Year)==0x48);
static_assert(offsetof(SaveRecord,Day)==0x4e);
static_assert(offsetof(SaveRecord,Second)==0x54);
struct ParticleOwner { std::uint8_t Unknown00[0xd0]; void** Begin; void** End; };
static_assert(offsetof(ParticleOwner,Begin)==0xd0);
static_assert(offsetof(ParticleOwner,End)==0xd8);
struct Damp4 { float Current[4], Target[4], Velocity[4], Unknown30, Rate; };
static_assert(offsetof(Damp4,Target)==0x10);
static_assert(offsetof(Damp4,Velocity)==0x20);
static_assert(offsetof(Damp4,Rate)==0x34);
struct SharedHeader { std::uint32_t Capacity, Unknown04[3], WriteOffset, Used; std::uint8_t Data[1]; };
static_assert(offsetof(SharedHeader,WriteOffset)==0x10);
static_assert(offsetof(SharedHeader,Used)==0x14);
static_assert(offsetof(SharedHeader,Data)==0x18);
struct SharedMemory { HANDLE Mapping, Mutex; SharedHeader* View; };
static_assert(offsetof(SharedMemory,Mutex)==8);
static_assert(offsetof(SharedMemory,View)==0x10);
struct Ray { float Origin[3], Unknown0c[3], Direction[3], Unit[3], Unknown30, Divisor; };
static_assert(offsetof(Ray,Direction)==0x18);
static_assert(offsetof(Ray,Unit)==0x24);
static_assert(offsetof(Ray,Divisor)==0x34);
struct Sphere { float Center[3], Radius; };
struct RayHit { std::uint8_t Details, Unknown01[3]; float Fraction, Unknown08, Normal[3], Point[3]; };
static_assert(offsetof(RayHit,Fraction)==4);
static_assert(offsetof(RayHit,Normal)==0xc);
static_assert(offsetof(RayHit,Point)==0x18);
}
namespace leaf {
// Original name unknown. Reserved names include their stored terminator in size.
std::int32_t Save_Record_Sort_Key_CN(const void* self,std::int32_t index) {
    const auto* records=static_cast<const DynamicVectorClass<SaveRecord>*>(self);
    if(index<0 || index>=records->ActiveCount) return 0;
    const auto& record=records->Vector[index];
    if(record.Name.size()==10 && std::char_traits<wchar_t>::compare(record.Name.data(),L"[AutoSave]",10)==0) return 0;
    if(record.Name.size()==11 && std::char_traits<wchar_t>::compare(record.Name.data(),L"[QuickSave]",11)==0) return 1;
    const std::uint32_t days=std::uint32_t{record.Year}*365U+std::uint32_t{record.Month}*31U+record.Day;
    const std::uint32_t seconds=((days*24U+record.Hour)*60U+record.Minute)*60U;
    return std::bit_cast<std::int32_t>(0x2f6257ffU-seconds-record.Second);
}
REIMPL_REPLACE(0x140054cc0,Save_Record_Sort_Key_CN);

// The last dot is removed even when it belongs to a directory component.
char* Lowercase_Without_Extension_CN(char* output,const char* input) {
    char temporary[1033];
    std::size_t length=0;
    do { temporary[length]=input[length]; } while(input[length++]!='\0');
    auto index=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(length-1)-1U);
    for(;index>=0;--index) if(temporary[index]=='.') { temporary[index]='\0'; break; }
    std::size_t i=0;
    do { output[i]=temporary[i]; } while(temporary[i++]!='\0');
    return foundation::Lowercase(output);
}
REIMPL_REPLACE(0x140143800,Lowercase_Without_Extension_CN);





void Smooth_Damp_Four_Components_CN(void* self,float dt) {
    auto* state=static_cast<Damp4*>(self);
    const float dx=state->Current[0]-state->Target[0],dy=state->Current[1]-state->Target[1];
    const float dz=state->Current[2]-state->Target[2],dw=state->Current[3]-state->Target[3];
    const float vx=state->Velocity[0],vz=state->Velocity[2],vw=state->Velocity[3];
    const float omega=state->Rate+state->Rate,x=omega*dt;
    const float tx=(dx*omega+vx)*dt,tz=(dz*omega+vz)*dt,tw=(dw*omega+vw)*dt;
    const float ypartial=dy*omega;
    const float decay=1.0f/((((x*0.235f)+0.48f)*x+1.0f)*x+1.0f);
    state->Velocity[0]=(vx-tx*omega)*decay;
    const float vy=state->Velocity[1],ty=(ypartial+vy)*dt;
    state->Velocity[1]=(vy-ty*omega)*decay;
    state->Velocity[2]=(vz-tz*omega)*decay;
    state->Velocity[3]=(vw-tw*omega)*decay;
    const float targetX=state->Target[0],targetY=state->Target[1],targetZ=state->Target[2],targetW=state->Target[3];
    state->Current[0]=(tx+dx)*decay+targetX;
    state->Current[1]=(ty+dy)*decay+targetY;
    state->Current[2]=(tz+dz)*decay+targetZ;
    state->Current[3]=(tw+dw)*decay+targetW;
}
REIMPL_REPLACE(0x140175f60,Smooth_Damp_Four_Components_CN);

char* Localize_Audio_Suffix_CN(char* input,std::int32_t language) {
    // Native process-shared workspace;the original copies without a length check.
    static char native_buffer[0x110]{};
    static const char* const waves[]={"_ENG.WAV","_GER.WAV","_FRE.WAV","_SPA.WAV","_ITA.WAV","_JAP.WAV","_KOR.WAV","_CHI.WAV","_RUS.WAV","_POL.WAV","_THA.WAV"};
    static const char* const mp3[]={"_ENG.MP3","_GER.MP3","_FRE.MP3","_SPA.MP3","_ITA.MP3","_JAP.MP3","_KOR.MP3","_CHI.MP3","_RUS.MP3","_POL.MP3","_THA.MP3"};
    if(language==0) return input;
    char* buffer=native_buffer;
    std::size_t i=0; do { buffer[i]=input[i]; } while(input[i++]!='\0');
    foundation::Uppercase(buffer);
    auto* table=waves;
    char* suffix=foundation::Find_Substring(buffer,table[0]);
    if(!suffix) { table=mp3; suffix=foundation::Find_Substring(buffer,table[0]); }
    if(!suffix) return input;
    const char* replacement=table[language];
    i=0; do { suffix[i]=replacement[i]; } while(replacement[i++]!='\0');
    return buffer;
}
REIMPL_REPLACE(0x140200240,Localize_Audio_Suffix_CN);

std::int32_t Write_Shared_Ring_CN(void* self,const void* input,std::uint32_t size,std::uint32_t timeout) {
    auto* owner=static_cast<SharedMemory*>(self);
    if(!owner->View) return 0;
    using Wait=DWORD(WINAPI*)(HANDLE,DWORD);
    const DWORD status=(*reimpl::at<Wait>(reimpl::Import::KERNEL32_WaitForSingleObject))(owner->Mutex,timeout);
    if(status==WAIT_TIMEOUT || status==WAIT_FAILED) return 0;
    std::int32_t result=0;
    auto* header=owner->View;
    if(header->Used+size<=header->Capacity) {
        auto* data=header->Data;
        auto* destination=data+header->WriteOffset;
        if(header->WriteOffset+size>header->Capacity) {
            const std::uint32_t first=header->Capacity-header->WriteOffset,remainder=size-first;
            foundation::Move_Bytes(destination,input,static_cast<std::size_t>(first));
            foundation::Move_Bytes(data,static_cast<const std::uint8_t*>(input)+first,static_cast<std::size_t>(remainder));
            owner->View->WriteOffset=remainder;
        } else {
            foundation::Move_Bytes(destination,input,static_cast<std::size_t>(size));
            owner->View->WriteOffset+=size;
        }
        owner->View->Used+=size;
        result=std::bit_cast<std::int32_t>(size);
    }
    using Release=BOOL(WINAPI*)(HANDLE);
    (*reimpl::at<Release>(reimpl::Import::KERNEL32_ReleaseMutex))(owner->Mutex);
    return result;
}
REIMPL_REPLACE(0x140201ef0,Write_Shared_Ring_CN);

bool Ray_Sphere_Intersection_CN(const void* rayData,const void* sphereData,void* hitData) {
    const auto* ray=static_cast<const Ray*>(rayData);
    const auto* sphere=static_cast<const Sphere*>(sphereData);
    auto* hit=static_cast<RayHit*>(hitData);
    const float dx=ray->Origin[0]-sphere->Center[0],dy=ray->Origin[1]-sphere->Center[1],dz=ray->Origin[2]-sphere->Center[2];
    const float b=((dx*ray->Unit[0]+dy*ray->Unit[1])+dz*ray->Unit[2])*2.0f;
    const float c=((dx*dx+dy*dy)+dz*dz)-sphere->Radius*sphere->Radius;
    const float discriminant=b*b-c*4.0f;
    if(discriminant<0.0f) return false;
    const float root=foundation::Square_Root(discriminant);
    const float t=((root-b)*0.5f)/ray->Divisor;
    if(!(hit->Fraction>t) || !(t>=0.0f)) return false;
    hit->Fraction=t;
    if(hit->Details) {
        const float z=t*ray->Direction[2]+ray->Origin[2],y=t*ray->Direction[1]+ray->Origin[1],x=t*ray->Direction[0]+ray->Origin[0];
        hit->Point[2]=z;hit->Point[1]=y;hit->Point[0]=x;
        const float normalX=hit->Point[0]-sphere->Center[0],normalY=hit->Point[1]-sphere->Center[1],normalZ=hit->Point[2]-sphere->Center[2];
        const float inverse=1.0f/sphere->Radius;
        hit->Normal[1]=normalY*inverse;hit->Normal[2]=normalZ*inverse;hit->Normal[0]=inverse*normalX;
    }
    return true;
}
REIMPL_REPLACE(0x14020c280,Ray_Sphere_Intersection_CN);
// Original name unknown. Cleanup continues after every failure; release status
// is ignored and a failed acquisition preserves all handles and the view.
bool Close_Shared_Memory_CN(void* self) {
    auto* owner=static_cast<SharedMemory*>(self);
    if(!owner->View) return false;
    using Wait=DWORD(WINAPI*)(HANDLE,DWORD);
    const auto status=(*reimpl::at<Wait>(reimpl::Import::KERNEL32_WaitForSingleObject))(owner->Mutex,0);
    if(status==WAIT_TIMEOUT || status==WAIT_FAILED) return false;
    using Unmap=BOOL(WINAPI*)(LPCVOID);
    using HandleOperation=BOOL(WINAPI*)(HANDLE);
    bool success=(*reimpl::at<Unmap>(reimpl::Import::KERNEL32_UnmapViewOfFile))(owner->View)!=0;
    if(!(*reimpl::at<HandleOperation>(reimpl::Import::KERNEL32_CloseHandle))(owner->Mapping)) success=false;
    (*reimpl::at<HandleOperation>(reimpl::Import::KERNEL32_ReleaseMutex))(owner->Mutex);
    if(!(*reimpl::at<HandleOperation>(reimpl::Import::KERNEL32_CloseHandle))(owner->Mutex)) success=false;
    owner->Mapping=nullptr;owner->View=nullptr;owner->Mutex=INVALID_HANDLE_VALUE;
    return success;
}
REIMPL_REPLACE(0x140201b60,Close_Shared_Memory_CN);
}
