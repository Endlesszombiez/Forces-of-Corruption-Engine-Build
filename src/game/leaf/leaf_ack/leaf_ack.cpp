#include "game/foundation/campaign_vectors.hpp"
#include "game/foundation/byte_compare.hpp"
#include "game/camera/effect_parameters.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/foundation/byte_memory.hpp"
#include "game/render/fog_resources.hpp"
#include "game/foundation/scanning.hpp"
// leaf_ack: camera parameters, fog grid filtering, and saved assertion records.
#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_ack/leaf_api_ack.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_kh/leaf_api_kh.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include <windows.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>

namespace {
template<class Fn> Fn Slot_ACK(void* object, std::size_t index) {
    return (*static_cast<Fn**>(object))[index];
}
// RTTI ParameterClass, 0x1407d8c70; slot 0 is RefCountClass::Add_Ref,
// 0x1401f92b0 (not a destructor). Both parameter specializations share it.
struct Parameter_ACK {
    void* VTable;
    std::uint32_t References;
    std::uint8_t Padding0c[4];
    const char* Name;
    const char* Description;
};
static_assert(offsetof(Parameter_ACK,VTable)==0);
static_assert(offsetof(Parameter_ACK,References)==8);
static_assert(offsetof(Parameter_ACK,Name)==0x10);
static_assert(offsetof(Parameter_ACK,Description)==0x18);
static_assert(sizeof(Parameter_ACK)==0x20);
struct String_Parameter_ACK { Parameter_ACK Base; game_stl::String Value; };
static_assert(offsetof(String_Parameter_ACK,Value)==0x20);
static_assert(sizeof(String_Parameter_ACK)==0x40);
struct Ranged_Parameter_ACK {
    Parameter_ACK Base; float Value; std::uint8_t Padding24[4]; float Minimum; float Maximum;
};
static_assert(offsetof(Ranged_Parameter_ACK,Value)==0x20);
static_assert(offsetof(Ranged_Parameter_ACK,Minimum)==0x28);
static_assert(offsetof(Ranged_Parameter_ACK,Maximum)==0x2c);
static_assert(sizeof(Ranged_Parameter_ACK)==0x30);
// CameraAnimeSpiral/CameraShake parameter-list initialization, 0x1407d9a80/9ed0.
struct Camera_Parameters_ACK {
    std::uint8_t Padding00[0x10]; DynamicVectorClass<void*> Parameters;
    std::uint8_t Padding28[0x10];
    std::int32_t EaseIn; std::int32_t EaseOut; std::int32_t XAmplitude;
    std::int32_t YAmplitude; std::int32_t Sixth; std::int32_t Seventh; std::int32_t Eighth;
};
static_assert(offsetof(Camera_Parameters_ACK,Parameters)==0x10);
static_assert(offsetof(Camera_Parameters_ACK,EaseIn)==0x38);
static_assert(offsetof(Camera_Parameters_ACK,EaseOut)==0x3c);
static_assert(offsetof(Camera_Parameters_ACK,XAmplitude)==0x40);
static_assert(offsetof(Camera_Parameters_ACK,YAmplitude)==0x44);
static_assert(offsetof(Camera_Parameters_ACK,Sixth)==0x48);
static_assert(offsetof(Camera_Parameters_ACK,Seventh)==0x4c);
static_assert(offsetof(Camera_Parameters_ACK,Eighth)==0x50);
// Renderable's plane equation is temporarily changed by the grid bounds query.
struct Plane_Renderable_ACK {
    std::uint8_t Padding00[0xf8]; float Normal[3]; float Distance;
};
static_assert(offsetof(Plane_Renderable_ACK,Normal)==0xf8);
static_assert(offsetof(Plane_Renderable_ACK,Distance)==0x104);
struct Grid_ACK {
    float Left; float Top; float Right; float Bottom; float PlaneOffset;
    std::uint8_t Padding14[0x350-0x14]; Plane_Renderable_ACK* Renderable;
    std::uint8_t Padding358[0x378-0x358]; std::uint8_t* Cells;
};
static_assert(offsetof(Grid_ACK,Left)==0);
static_assert(offsetof(Grid_ACK,Top)==4);
static_assert(offsetof(Grid_ACK,Right)==8);
static_assert(offsetof(Grid_ACK,Bottom)==0xc);
static_assert(offsetof(Grid_ACK,PlaneOffset)==0x10);
static_assert(offsetof(Grid_ACK,Renderable)==0x350);
static_assert(offsetof(Grid_ACK,Cells)==0x378);
struct Grid_Rect_ACK { std::int32_t Left, Right, Top, Bottom; };
static_assert(offsetof(Grid_Rect_ACK,Left)==0);
static_assert(offsetof(Grid_Rect_ACK,Right)==4);
static_assert(offsetof(Grid_Rect_ACK,Top)==8);
static_assert(offsetof(Grid_Rect_ACK,Bottom)==0xc);
static_assert(sizeof(Grid_Rect_ACK)==0x10);
// 0x140478b80's array element, also at globals 0x140a45ce8 and 0x140a45d00.
struct Assert_Record_ACK { game_stl::String File; std::int32_t Line; std::int32_t Occurrences; };
static_assert(offsetof(Assert_Record_ACK,File)==0);
static_assert(offsetof(Assert_Record_ACK,Line)==0x20);
static_assert(offsetof(Assert_Record_ACK,Occurrences)==0x24);
static_assert(sizeof(Assert_Record_ACK)==0x28);
using Assert_Vector_ACK = DynamicVectorClass<Assert_Record_ACK>;

std::int32_t Add_Wrapped_ACK(std::int32_t a,std::int32_t b) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a)+static_cast<std::uint32_t>(b));
}
std::int32_t Truncate_ACK(float value) { return _mm_cvttss_si32(_mm_set_ss(value)); }
// The original does cvttss2si, subtracts the sign bit if inexact, converts
// back to float, and converts a second time. Preserve both conversions.
std::int32_t Floor_Pixel_ACK(float value) {
    std::int32_t truncated=Truncate_ACK(value);
    if(truncated!=std::numeric_limits<std::int32_t>::min() && static_cast<float>(truncated)!=value)
        value=static_cast<float>(Add_Wrapped_ACK(truncated,std::signbit(value)?-1:0));
    return Truncate_ACK(value);
}
std::int32_t Clamp_Pixel_ACK(std::int32_t pixel,std::int32_t limit) {
    if(pixel<0) return 0;
    return pixel>limit?limit:pixel;
}
void Clear_Assert_Vector_ACK(Assert_Vector_ACK* vector) {
    if(!vector->Vector) return;
    if(vector->IsAllocated) {
        HANDLE heap=(*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
        (*reimpl::at<BOOL(WINAPI*)(HANDLE,DWORD,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,vector->Vector);
    } else leaf::Destroy_String_Record_KR(vector->Vector,3);
    vector->VectorMax=0;
    vector->Vector=nullptr;
    vector->ActiveCount=0;
}
Assert_Record_ACK* Allocate_Assert_Array_ACK(std::uint64_t count) {
    const auto maximum=std::numeric_limits<std::uint64_t>::max();
    std::uint64_t bytes=count>maximum/sizeof(Assert_Record_ACK)?maximum:count*sizeof(Assert_Record_ACK);
    bytes=bytes>maximum-8?maximum:bytes+8;
    auto* storage=static_cast<std::uint64_t*>(reimpl::original<void*(*)(std::uint64_t)>(0x140769c9c)(bytes));
    if(!storage) return nullptr;
    *storage=count;
    auto* records=reinterpret_cast<Assert_Record_ACK*>(storage+1);
    // The array constructor zeroes a qword of the small buffer, not all 16 bytes.
    for(std::uint64_t i=0;i<count;++i) {
        records[i].File.Pointer=nullptr;
        records[i].File.Size=0;
        records[i].File.Capacity=15;
    }
    return records;
}
void Copy_Assert_Record_ACK(Assert_Record_ACK* destination,const Assert_Record_ACK* source,bool line_first) {
    if(destination!=source) leaf::Assign_String_TA(&destination->File,source->File.c_str(),source->File.Size);
    if(line_first) { destination->Line=source->Line; destination->Occurrences=source->Occurrences; }
    else { destination->Occurrences=source->Occurrences; destination->Line=source->Line; }
}
} // namespace

namespace leaf {
std::int32_t Append_Parameter_ACK(void* self,void* parameter) {
    // ParameterClass slot 0, Add_Ref (0x1401f92b0), this only, return ignored.
    Slot_ACK<void(*)(void*)>(parameter,0)(parameter);
    auto* vector=static_cast<DynamicVectorClass<void*>*>(self);
    const std::int32_t capacity=vector->VectorMax;
    std::int32_t index=vector->ActiveCount;
    if(index>=capacity) {
        const std::int32_t growth=std::max(capacity/10,10);
        Resize_Pointer_Vector_BV(vector,static_cast<std::uint32_t>(Add_Wrapped_ACK(capacity,growth)),0,1);
        index=vector->ActiveCount;
    }
    vector->Vector[index]=parameter;
    const auto previous=vector->ActiveCount;
    vector->ActiveCount=Add_Wrapped_ACK(previous,1);
    return previous;
}
REIMPL_REPLACE(0x1407d6470,leaf::Append_Parameter_ACK);

void Compute_Grid_Bounds_ACK(void* self,std::uintptr_t context,std::int32_t width,std::int32_t height,void* output) {
    auto* grid=static_cast<Grid_ACK*>(self);
    float minimum[2]={0,0},maximum[2]={0,0};
    Min_Max_Record_XY(grid->Renderable,context,minimum,maximum);
    const float fw=static_cast<float>(width),fh=static_cast<float>(height);
    // Evaluation order follows the four conversion sequences in 0x1407dbdf0.
    const auto right=Floor_Pixel_ACK(fw*maximum[0]);
    const auto top=Floor_Pixel_ACK(fh*minimum[1]);
    const auto bottom=Floor_Pixel_ACK(fh*maximum[1]);
    const auto left=Floor_Pixel_ACK(fw*minimum[0]);
    Grid_Rect_ACK result{Clamp_Pixel_ACK(Add_Wrapped_ACK(left,-2),width),
        Clamp_Pixel_ACK(Add_Wrapped_ACK(right,2),width),
        Clamp_Pixel_ACK(Add_Wrapped_ACK(top,-2),height),
        Clamp_Pixel_ACK(Add_Wrapped_ACK(bottom,2),height)};
    // ucomiss/je also skips the second query for NaN.
    if(grid->PlaneOffset!=0.0f && !std::isnan(grid->PlaneOffset)) {
        auto* plane=grid->Renderable;
        const float distance=plane->Distance;
        const float nx=plane->Normal[0],ny=plane->Normal[1],nz=plane->Normal[2];
        plane->Normal[0]=0.0f; plane->Normal[1]=0.0f; plane->Normal[2]=1.0f;
        plane->Distance=distance+grid->PlaneOffset;
        Min_Max_Record_XY(grid->Renderable,context,minimum,maximum);
        const auto l=Clamp_Pixel_ACK(Floor_Pixel_ACK(fw*minimum[0]),width);
        if(l<=result.Left) result.Left=l;
        const auto r=Clamp_Pixel_ACK(Floor_Pixel_ACK(fw*maximum[0]),width);
        if(result.Right<=r) result.Right=r;
        const auto t=Clamp_Pixel_ACK(Floor_Pixel_ACK(fh*minimum[1]),height);
        if(t<=result.Top) result.Top=t;
        const auto b=Clamp_Pixel_ACK(Floor_Pixel_ACK(fh*maximum[1]),height);
        if(result.Bottom<=b) result.Bottom=b;
        plane=grid->Renderable;
        plane->Normal[0]=nx; plane->Normal[1]=ny; plane->Normal[2]=nz; plane->Distance=distance;
    }
    if(output) *static_cast<Grid_Rect_ACK*>(output)=result;
    // Rule 15: only query/compare temporaries reach RAX.
}
REIMPL_REPLACE(0x1407dbdf0,leaf::Compute_Grid_Bounds_ACK);

void Filter_Grid_ACK(void* self,void* context,std::uint32_t width,std::int32_t height,void* source,void* baseline,std::int32_t amount,std::uint32_t mode,float scale) {
    if(!Ensure_Texture_And_Buffer_Size(self,static_cast<std::int32_t>(width),height)) return;
    auto* grid=static_cast<Grid_ACK*>(self);
    Grid_Rect_ACK rect;
    Compute_Grid_Bounds_ACK(self,reinterpret_cast<std::uintptr_t>(context),static_cast<std::int32_t>(width),height,&rect);
    const Grid_Rect_ACK original=rect;
    const auto decrease=Truncate_ACK(static_cast<float>(amount)*scale);
    reimpl::original<void(*)(void*,std::int32_t,std::int32_t,void*)>(0x1407dc220)(self,height,static_cast<std::int32_t>(width),&rect);
    const auto* input=static_cast<const std::uint8_t*>(source);
    const auto* prior=static_cast<const std::uint8_t*>(baseline);
    if(rect.Top<rect.Bottom) {
        std::int64_t row=static_cast<std::int32_t>(static_cast<std::uint32_t>(rect.Top)*width);
        const std::uint32_t rows=static_cast<std::uint32_t>(rect.Bottom)-static_cast<std::uint32_t>(rect.Top);
        for(std::uint32_t y=0;y<rows;++y) {
            if(rect.Left<rect.Right) {
                const std::uint32_t columns=static_cast<std::uint32_t>(rect.Right)-static_cast<std::uint32_t>(rect.Left);
                std::int64_t x=rect.Left;
                for(std::uint32_t n=0;n<columns;++n,++x) {
                    std::uint8_t value=input[row+x];
                    if(value>0xee) {
                        const auto adjusted=Add_Wrapped_ACK(static_cast<std::int32_t>(value)-prior[row+x],amount);
                        value=adjusted<255?static_cast<std::uint8_t>(adjusted):std::uint8_t{255};
                    } else {
                        const auto adjusted=Add_Wrapped_ACK(value,static_cast<std::int32_t>(0U-static_cast<std::uint32_t>(decrease)));
                        value=adjusted>0?static_cast<std::uint8_t>(adjusted):std::uint8_t{0};
                    }
                    grid->Cells[row+x]=engine::graphics::fog::Alpha_Table()[value];
                }
            }
            row+=static_cast<std::int32_t>(width);
        }
    }
    reimpl::original<void(*)(void*,std::uint32_t,std::uint32_t,void*,const void*,std::uint32_t)>(0x1407dbc70)(self,width,static_cast<std::uint32_t>(height),&rect,&original,mode);
}
REIMPL_REPLACE(0x1407db070,leaf::Filter_Grid_ACK);

void Resize_Assert_Records_ACK(void* self,std::int32_t capacity,std::uint8_t activate,std::uint8_t preserve) {
    auto* vector=static_cast<Assert_Vector_ACK*>(self);
    if(capacity==0) {
        // 0x1404790f0 has this exact clear behavior and no return value.
        ::engine::resources::Clear_Campaign_Override_Values(self);
    } else if(!vector->Vector) {
        Assert_Record_ACK* records;
        const auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity));
        if(vector->IsAllocated) {
            HANDLE heap=(*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
            records=static_cast<Assert_Record_ACK*>((*reimpl::at<void*(WINAPI*)(HANDLE,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,count*0x28));
        } else records=Allocate_Assert_Array_ACK(count);
        vector->Vector=records; vector->VectorMax=capacity; vector->ActiveCount=0;
    } else {
        Assert_Record_ACK* records;
        const auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity));
        if(vector->IsAllocated) {
            HANDLE heap=(*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
            records=static_cast<Assert_Record_ACK*>((*reimpl::at<void*(WINAPI*)(HANDLE,DWORD,void*,SIZE_T)>(reimpl::Import::KERNEL32_HeapReAlloc))(heap,0,vector->Vector,count*0x28));
        } else {
            records=Allocate_Assert_Array_ACK(count);
            if(preserve) {
                const std::int32_t copied=std::min(capacity,vector->VectorMax);
                for(std::int32_t i=0;i<copied;++i) Copy_Assert_Record_ACK(records+i,vector->Vector+i,true);
            }
            if(vector->Vector) Destroy_String_Record_KR(vector->Vector,3);
        }
        vector->Vector=records; vector->VectorMax=capacity;
        vector->ActiveCount=std::min(vector->ActiveCount,capacity);
    }
    if(activate) vector->ActiveCount=vector->VectorMax;
    // Rule 15: RAX is an array-construction/capacity temporary.
}
REIMPL_REPLACE(0x1407d7f70,leaf::Resize_Assert_Records_ACK);

void Filter_Grid_With_Callback_ACK(void* self,void* context,std::uint32_t width,std::int32_t height,void* source,void* baseline,std::int32_t amount,std::uint32_t mode,float scale,void* callback) {
    struct Sample { float Position[3]; std::uint8_t Padding0c[4]; };
    static_assert(sizeof(Sample)==0x10); // [rsp+40..4f], next local at +50.
    static_assert(offsetof(Sample,Position)==0);
    Sample point; point.Position[0]=0; point.Position[1]=0; point.Position[2]=0;
    if(!Ensure_Texture_And_Buffer_Size(self,static_cast<std::int32_t>(width),height)) return;
    auto* grid=static_cast<Grid_ACK*>(self);
    Grid_Rect_ACK rect;
    Compute_Grid_Bounds_ACK(self,reinterpret_cast<std::uintptr_t>(context),static_cast<std::int32_t>(width),height,&rect);
    const Grid_Rect_ACK original=rect;
    const auto decrease=Truncate_ACK(static_cast<float>(amount)*scale);
    reimpl::original<void(*)(void*,std::int32_t,std::int32_t,void*)>(0x1407dc220)(self,height,static_cast<std::int32_t>(width),&rect);
    const auto* input=static_cast<const std::uint8_t*>(source);
    const auto* prior=static_cast<const std::uint8_t*>(baseline);
    if(rect.Top<rect.Bottom) {
        std::int64_t row=static_cast<std::int32_t>(static_cast<std::uint32_t>(rect.Top)*width);
        std::int32_t y=rect.Top;
        do {
            std::int32_t x=rect.Left;
            std::int64_t index=row+static_cast<std::int64_t>(x);
            if(x<rect.Right) do {
                std::uint8_t value=input[index];
                if(value>0xee) {
                    const auto adjusted=Add_Wrapped_ACK(static_cast<std::int32_t>(value)-prior[index],amount);
                    value=adjusted<255?static_cast<std::uint8_t>(adjusted):std::uint8_t{255};
                } else {
                    const auto adjusted=Add_Wrapped_ACK(value,static_cast<std::int32_t>(0U-static_cast<std::uint32_t>(decrease)));
                    value=adjusted>0?static_cast<std::uint8_t>(adjusted):std::uint8_t{0};
                }
                value=engine::graphics::fog::Alpha_Table()[value];
                if(value>0x40) {
                    const float dx=grid->Right-grid->Left;
                    float px=static_cast<float>(x),py=static_cast<float>(y);
                    const float fw=static_cast<float>(static_cast<std::int32_t>(width));
                    px=px+0.5f; py=py+0.5f;
                    px=px/fw;
                    const float fh=static_cast<float>(height);
                    px=px*dx;
                    const float dy=grid->Top-grid->Bottom;
                    px=px+grid->Left;
                    py=py/fh;
                    point.Position[0]=px;
                    py=py*dy;
                    point.Position[1]=py+grid->Bottom;
                    // SpaceReinforceFOWSampler slot 0, 0x1404d92d0: RCX
                    // self, RDX sample, uint32 EAX (only AL consumed here).
                    // Caller 0x1404d8de0 constructs vtable 0x1408795d8.
                    value=static_cast<std::uint8_t>(Slot_ACK<std::uint32_t(*)(void*,void*)>(callback,0)(callback,&point));
                }
                grid->Cells[index]=value;
                ++index;
                x=Add_Wrapped_ACK(x,1);
            } while(x<rect.Right);
            row+=static_cast<std::int32_t>(width);
            y=Add_Wrapped_ACK(y,1);
        } while(y<rect.Bottom);
    }
    reimpl::original<void(*)(void*,std::uint32_t,std::uint32_t,void*,const void*,std::uint32_t)>(0x1407dbc70)(self,width,static_cast<std::uint32_t>(height),&rect,&original,mode);
}
REIMPL_REPLACE(0x1407db250,leaf::Filter_Grid_With_Callback_ACK);
} // namespace leaf

namespace {
void Copy_Construct_Parameter_String_ACK(game_stl::String* destination,const game_stl::String* source) {
    destination->Pointer=nullptr; destination->Size=0; destination->Capacity=15;
    if(destination==source) return;
    const char* data=source->c_str();
    const std::uint64_t size=source->Size;
    if(size<=15) {
        destination->Size=size;
        foundation::Move_Bytes(destination->Buffer,data,size);
        destination->Buffer[size]=0;
    } else {
        if(size>0x7fffffffffffffffULL) leaf::Throw_Vector_Too_Long_RW();
        std::uint64_t capacity=size|15;
        if(capacity>0x7fffffffffffffffULL) capacity=0x7fffffffffffffffULL;
        else capacity=std::max(capacity,std::uint64_t{22});
        char* storage=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1));
        destination->Size=size; destination->Capacity=capacity;
        foundation::Move_Bytes(storage,data,size);
        storage[size]=0;
        destination->Pointer=storage;
    }
}
String_Parameter_ACK* Create_Name_Parameter_ACK(std::uintptr_t text,std::uint64_t length,std::uintptr_t description) {
    auto* parameter=static_cast<String_Parameter_ACK*>(game_stl::Game_New(0x40));
    if(parameter) {
        game_stl::String temporary;
        temporary.Pointer=nullptr; temporary.Size=0; temporary.Capacity=15;
        leaf::Assign_String_TA(&temporary,engine::camera::Camera_Parameter_Literal(text),length);
        // Reuse the same native ParameterClass constructor through its narrow facade.
        leaf::Construct_Parameter_KF(parameter,engine::camera::Camera_Parameter_Literal(0x140851640),engine::camera::Camera_Parameter_Literal(description));
        *reinterpret_cast<void***>(parameter)=engine::camera::Parameter_Table(engine::camera::Parameter_Kind::String);
        Copy_Construct_Parameter_String_ACK(&parameter->Value,&temporary);
        // Only deallocation is present; no reset of the dying stack string.
        if(temporary.Capacity>=16) game_stl::Deallocate_Bytes(temporary.Pointer,temporary.Capacity+1);
    }
    return parameter;
}
Ranged_Parameter_ACK* Create_Ranged_Parameter_ACK(std::uintptr_t name,std::uintptr_t description,float value,float maximum) {
    auto* parameter=static_cast<Ranged_Parameter_ACK*>(game_stl::Game_New(0x30));
    if(parameter) {
        leaf::Construct_Parameter_KF(parameter,engine::camera::Camera_Parameter_Literal(name),engine::camera::Camera_Parameter_Literal(description));
        parameter->Value=value;
        *reinterpret_cast<void***>(parameter)=engine::camera::Parameter_Table(engine::camera::Parameter_Kind::Ranged);
        parameter->Minimum=0.0f; parameter->Maximum=maximum;
    }
    return parameter;
}
// The loader inlines the same resize as 0x1407d7f70. Its R15 holds the
// minimum increment, then (on first allocation) the XOR used to replace
// the capacity bits. That register is reused as the second vector's minimum.
void Grow_Loaded_Asserts_ACK(Assert_Vector_ACK* vector,std::int32_t& minimum) {
    const auto old_capacity=vector->VectorMax;
    if(vector->ActiveCount<old_capacity) return;
    const auto increment=old_capacity/10<10?minimum:old_capacity/10;
    const auto capacity=Add_Wrapped_ACK(old_capacity,increment);
    minimum=capacity;
    const bool empty=vector->Vector==nullptr;
    leaf::Resize_Assert_Records_ACK(vector,capacity,0,1);
    if(capacity==0) minimum=10;
    else if(empty) minimum=static_cast<std::int32_t>((static_cast<std::uint32_t>(capacity)^static_cast<std::uint32_t>(old_capacity))&0x7fffffffU);
}
void Append_Loaded_Assert_ACK(Assert_Vector_ACK* vector,const Assert_Record_ACK* record,std::int32_t& minimum) {
    Grow_Loaded_Asserts_ACK(vector,minimum);
    const auto index=vector->ActiveCount;
    vector->ActiveCount=Add_Wrapped_ACK(index,1);
    Copy_Assert_Record_ACK(vector->Vector+index,record,false);
}
// 0x1401a84b0 and 0x1401a8510 are variadic CRT formatting wrappers. The
// KJ headers expose GUID-specific adapters that expand a fields array, not
// their real ABI; these calls need the actual variadic entry point.
using Bounded_Format_ACK=std::int32_t(*)(char*,std::uint64_t,const char*,...);
using Scan_ACK=std::int32_t(*)(const char*,const char*,...);
void Append_Assert_Message_ACK(const char* text) {
    char* end=reimpl::at<char>(0x140b3cd90);
    while(*end) ++end;
    do { *end++=*text; } while(*text++);
}
void Remember_Assert_ACK(Assert_Vector_ACK* vector,const Assert_Record_ACK* record) {
    const auto capacity=vector->VectorMax;
    if(vector->ActiveCount>=capacity) {
        const auto increment=std::max(capacity/10,10);
        leaf::Resize_Assert_Records_ACK(vector,Add_Wrapped_ACK(capacity,increment),0,1);
    }
    const auto index=vector->ActiveCount;
    vector->ActiveCount=Add_Wrapped_ACK(index,1);
    Copy_Assert_Record_ACK(vector->Vector+index,record,true);
}
} // namespace

namespace leaf {
void Initialize_Camera_Spiral_Parameters_ACK(void* self) {
    auto* camera=static_cast<Camera_Parameters_ACK*>(self);
    // 0x1407d6460 is the pure tail thunk to the recovered list clear.
    DynamicVectorRefClass_Clear_OY(&camera->Parameters);
    Append_Parameter_ACK(&camera->Parameters,Create_Name_Parameter_ACK(0x1408fefd8,26,0x1408feff8));
    camera->EaseOut=Append_Parameter_ACK(&camera->Parameters,Create_Ranged_Parameter_ACK(0x14085c388,0x1408fee98,0.0f,1.0f));
    camera->EaseIn=Append_Parameter_ACK(&camera->Parameters,Create_Ranged_Parameter_ACK(0x14085c380,0x1408feec8,0.5f,1.0f));
    camera->XAmplitude=Append_Parameter_ACK(&camera->Parameters,Create_Ranged_Parameter_ACK(0x14085c350,0x1408fef00,1.0f,1000.0f));
    camera->YAmplitude=Append_Parameter_ACK(&camera->Parameters,Create_Ranged_Parameter_ACK(0x14085c360,0x1408fef28,1.0f,1000.0f));
    camera->Sixth=Append_Parameter_ACK(&camera->Parameters,Create_Ranged_Parameter_ACK(0x140875bd8,0x1408ff020,1.0f,1000.0f));
    camera->Seventh=Append_Parameter_ACK(&camera->Parameters,Create_Ranged_Parameter_ACK(0x14085c330,0x1408fef50,10.0f,1000.0f));
    camera->Eighth=Append_Parameter_ACK(&camera->Parameters,Create_Ranged_Parameter_ACK(0x14085c340,0x1408fef68,0.0f,1000.0f));
    // Rule 15: append's index was consumed by the final field store.
}
REIMPL_REPLACE(0x1407d9a80,leaf::Initialize_Camera_Spiral_Parameters_ACK);

void Initialize_Camera_Shake_Parameters_ACK(void* self) {
    auto* camera=static_cast<Camera_Parameters_ACK*>(self);
    DynamicVectorRefClass_Clear_OY(&camera->Parameters);
    Append_Parameter_ACK(&camera->Parameters,Create_Name_Parameter_ACK(0x1408fee60,19,0x1408fee78));
    camera->EaseOut=Append_Parameter_ACK(&camera->Parameters,Create_Ranged_Parameter_ACK(0x14085c388,0x1408fee98,0.0f,1.0f));
    camera->EaseIn=Append_Parameter_ACK(&camera->Parameters,Create_Ranged_Parameter_ACK(0x14085c380,0x1408feec8,0.5f,1.0f));
    camera->XAmplitude=Append_Parameter_ACK(&camera->Parameters,Create_Ranged_Parameter_ACK(0x14085c350,0x1408fef00,1.0f,1000.0f));
    camera->YAmplitude=Append_Parameter_ACK(&camera->Parameters,Create_Ranged_Parameter_ACK(0x14085c360,0x1408fef28,1.0f,1000.0f));
    camera->Sixth=Append_Parameter_ACK(&camera->Parameters,Create_Ranged_Parameter_ACK(0x14085c330,0x1408fef50,10.0f,1000.0f));
    camera->Seventh=Append_Parameter_ACK(&camera->Parameters,Create_Ranged_Parameter_ACK(0x14085c340,0x1408fef68,0.0f,1000.0f));
    camera->Eighth=Append_Parameter_ACK(&camera->Parameters,Create_Ranged_Parameter_ACK(0x14085c370,0x1408fef80,0.0f,90.0f));
}
REIMPL_REPLACE(0x1407d9ed0,leaf::Initialize_Camera_Shake_Parameters_ACK);

void Load_Saved_Asserts_ACK() {
    HANDLE file=(*reimpl::at<HANDLE(WINAPI*)(LPCSTR,DWORD,DWORD,LPSECURITY_ATTRIBUTES,DWORD,DWORD,HANDLE)>(reimpl::Import::KERNEL32_CreateFileA))(
        *reimpl::at<const char*>(0x140a45ce0),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(file==INVALID_HANDLE_VALUE) return;
    DWORD high=0;
    const DWORD size=(*reimpl::at<DWORD(WINAPI*)(HANDLE,DWORD*)>(reimpl::Import::KERNEL32_GetFileSize))(file,&high);
    DWORD bytes_read=0;
    auto* saved=reimpl::at<Assert_Vector_ACK>(0x140a45d00);
    auto* active=reimpl::at<Assert_Vector_ACK>(0x140a45ce8);
    Clear_Assert_Vector_ACK(saved);
    Clear_Assert_Vector_ACK(active);
    auto* buffer=static_cast<char*>(reimpl::original<void*(*)(std::uint64_t)>(0x140769c9c)(size));
    (*reimpl::at<BOOL(WINAPI*)(HANDLE,void*,DWORD,DWORD*,OVERLAPPED*)>(reimpl::Import::KERNEL32_ReadFile))(file,buffer,size,&bytes_read,nullptr);
    (*reimpl::at<BOOL(WINAPI*)(HANDLE)>(reimpl::Import::KERNEL32_CloseHandle))(file);
    std::int32_t count;
    std::memcpy(&count,buffer,sizeof(count));
    char* cursor=buffer+sizeof(count);
    std::int32_t line=0;
    char filename[8200]; // [rsp+80..2087], before the saved nonvolatile registers.
    for(std::int32_t index=0;index<count;++index) {
        if(foundation::scanning::Narrow(cursor,"%d, %s\015\012",&line,filename)!=2) break;
        Assert_Record_ACK record;
        record.File.Pointer=nullptr; record.File.Size=0; record.File.Capacity=15;
        Assign_String_TA(&record.File,filename,std::strlen(filename));
        record.Line=line; record.Occurrences=0;
        std::int32_t minimum=10;
        Append_Loaded_Assert_ACK(active,&record,minimum);
        Append_Loaded_Assert_ACK(saved,&record,minimum);
        cursor+=std::strlen(cursor)+1;
        const bool at_end=reinterpret_cast<std::uintptr_t>(cursor)>=reinterpret_cast<std::uintptr_t>(buffer)+size;
        if(record.File.Capacity>=16) game_stl::Deallocate_Bytes(record.File.Pointer,record.File.Capacity+1);
        if(at_end) break;
    }
    // Sized delete forwards to free; its residual RDX is don't-care (rule 8).
    reimpl::original<void(*)(void*,std::uint64_t)>(0x140769c94)(buffer,0);
    // Rule 15: only residual call/compare results are returned.
}
REIMPL_REPLACE(0x1407d76a0,leaf::Load_Saved_Asserts_ACK);

void Report_Assertion_ACK(const char* expression,const char* filename,std::int32_t line) {
    bool found=false;
    if(*reimpl::at<std::uint8_t>(0x140b3cd8e)==0) {
        Load_Saved_Asserts_ACK();
        *reimpl::at<std::uint8_t>(0x140b3cd8e)=1;
    }
    auto* active=reimpl::at<Assert_Vector_ACK>(0x140a45ce8);
    std::int32_t count=active->ActiveCount;
    bool describe=true;
    for(std::int32_t i=0;i<count;++i) {
        auto* record=active->Vector+i;
        const std::size_t size=std::strlen(filename);
        if(record->File.Size==size) {
            const auto comparison=foundation::Compare_Byte_Spans(record->File.c_str(),filename,record->File.Size);
            if(comparison==0 && record->Line==line) {
                const auto occurrences=record->Occurrences;
                found=true;
                record->Occurrences=Add_Wrapped_ACK(occurrences,1);
                count=active->ActiveCount;
                if(occurrences>2) describe=false;
            }
        }
    }
    char temporary[256]; // 255-byte formatted string, followed by an explicit NUL.
    char program[0x110]; // [rbp+50..15f], next local: stack trace at +160.
    char* message=reimpl::at<char>(0x140b3cd90);
    if(describe) {
        const DWORD length=(*reimpl::at<DWORD(WINAPI*)(HMODULE,LPSTR,DWORD)>(reimpl::Import::KERNEL32_GetModuleFileNameA))(nullptr,program,0x104);
        if(length==0) {
            const std::uint64_t unknown=0x006e776f6e6b6e55ULL;
            std::memcpy(program,&unknown,sizeof(unknown));
        }
        Format_Narrow_Unbounded_Flagged_IY(message,"Assertion failed!\012");
        temporary[255]=0;
        reimpl::original<Bounded_Format_ACK>(0x1401a84b0)(temporary,255,"Program: %s\012",program);
        Append_Assert_Message_ACK(temporary);
        reimpl::original<Bounded_Format_ACK>(0x1401a84b0)(temporary,255,"File: %s\012",filename);
        Append_Assert_Message_ACK(temporary);
        reimpl::original<Bounded_Format_ACK>(0x1401a84b0)(temporary,255,"Line: %d\012",line);
        Append_Assert_Message_ACK(temporary);
        reimpl::original<Bounded_Format_ACK>(0x1401a84b0)(temporary,255,"Expr: %s\012",expression);
        Append_Assert_Message_ACK(temporary);
    }
    if(found) return;
    Format_Narrow_Unbounded_Flagged_IY(temporary,"\012Stack:\012");
    Append_Assert_Message_ACK(temporary);
    std::uintptr_t frames[128];
    foundation::Fill_Bytes(frames,0,0x400);
    // 0x14023b630 is a folded return-zero stub, reading no arguments. The
    // original call site supplies (frames,127,0), all ignored by that body.
    const auto captured=static_cast<std::int32_t>(Return_Zero_RZ());
    for(std::int32_t depth=1;depth<captured;++depth) {
        for(std::int32_t indent=0;indent<depth;++indent) Append_Assert_Message_ACK("  ");
        Format_Narrow_Unbounded_Flagged_IY(temporary,"%p  ",frames[depth]);
        Append_Assert_Message_ACK(temporary);
        const char* symbol=Describe_Symbol_Address(frames[depth]);
        if(!symbol) symbol="Unknown";
        if(std::strlen(symbol)+std::strlen(message)>0x3f00) break;
        Append_Assert_Message_ACK(symbol);
        Append_Assert_Message_ACK("\012");
    }
    bool persist=false;
    if(*reimpl::at<std::uint8_t>(0x140b3cd8c)==0) {
        auto* depth=reimpl::at<std::int32_t>(0x140b3cd88);
        *depth=Add_Wrapped_ACK(*depth,1);
        const int choice=(*reimpl::at<int(WINAPI*)(HWND,LPCSTR,LPCSTR,UINT)>(reimpl::Import::USER32_MessageBoxA))(nullptr,message,"Petroglyph:",0x12212);
        if(choice==3) {
            reimpl::original<std::int32_t(*)(std::int32_t)>(0x140796388)(0x16);
            reimpl::original<void(*)(std::int32_t)>(0x14078c0fc)(3);
            __assume(0);
        }
        if(choice==4) {
            __debugbreak();
            if(*depth>0) *depth=Add_Wrapped_ACK(*depth,-1);
            return;
        }
        if(choice!=5 || (*reimpl::at<int(WINAPI*)(HWND,LPCSTR,LPCSTR,UINT)>(reimpl::Import::USER32_MessageBoxA))(nullptr,"Ignore further occurrences of this assert?","Petroglyph:",0x12014)!=6) {
            if(*depth>0) *depth=Add_Wrapped_ACK(*depth,-1);
            return;
        }
        persist=true;
    }
    Assert_Record_ACK record;
    record.File.Pointer=nullptr; record.File.Size=0; record.File.Capacity=15;
    Assign_String_TA(&record.File,filename,std::strlen(filename));
    record.Line=line; record.Occurrences=1;
    Remember_Assert_ACK(active,&record);
    if(persist && (*reimpl::at<std::uint8_t>(0x140b3cd8d)!=0 || reimpl::original<std::uint8_t(*)()>(0x14020e2b0)()==1)) {
        Remember_Assert_ACK(reimpl::at<Assert_Vector_ACK>(0x140a45d00),&record);
        reimpl::original<void(*)()>(0x1407d81c0)();
    }
    if(record.File.Capacity>=16) game_stl::Deallocate_Bytes(record.File.Pointer,record.File.Capacity+1);
    auto* depth=reimpl::at<std::int32_t>(0x140b3cd88);
    if(*depth>0) *depth=Add_Wrapped_ACK(*depth,-1);
    // Rule 15: no path supplies a deliberate return value.
}
REIMPL_REPLACE(0x1407d6e10,leaf::Report_Assertion_ACK);
} // namespace leaf
