#include "game/modes/mode_vectors.hpp"
#include "game/foundation/memory.hpp"
#include "game/application/development_session.hpp"
#include "game/modes/manager.hpp"
#include "game/events/factory.hpp"
#include "game/ui/custom_image.hpp"
#include "game/input/cursor_resources.hpp"
#include "game/render/texture_references.hpp"
#include "game/render/mesh_support.hpp"
#include "game/render/memory_usage.hpp"
#include "game/render/device_state.hpp"
#include "game/threading/thread_identity.hpp"
// Group po: indirect-call recoveries. Original names unknown where descriptive.
#include "game/leaf/leaf_a/float4_access.hpp"
#include "leaf_api_po.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/collision/collision_common.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include <windows.h>
#include <d3d9.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
template<class F> F Slot(void* p,std::size_t n) { return (*static_cast<F**>(p))[n]; }
// RefCountClass slots 0/1 in TextureClass, alD3dMesh and alD3dEffectInstance:
// 1401f92b0/1401f92c0 both uint32(this), no other arguments.
std::uint32_t Add(void* p) { return Slot<std::uint32_t(*)(void*)>(p,0)(p); }
std::uint32_t Release(void* p) { return Slot<std::uint32_t(*)(void*)>(p,1)(p); }
HANDLE Heap() { return (*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))(); }
void* Heap_Alloc(std::size_t n) { return (*reimpl::at<LPVOID(WINAPI*)(HANDLE,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc))(Heap(),0,n); }
void* Heap_Realloc(void* p,std::size_t n) { return (*reimpl::at<LPVOID(WINAPI*)(HANDLE,DWORD,LPVOID,SIZE_T)>(reimpl::Import::KERNEL32_HeapReAlloc))(Heap(),0,p,n); }
// DynamicVectorClass layout; signed 31-bit capacity, high bit selects process heap.
template<class T> struct Dynamic { void* VTable; T* Data; std::int32_t Count; std::uint32_t Flags; };
using PtrVector=Dynamic<void*>;
FIELD(PtrVector,VTable,0); FIELD(PtrVector,Data,8); FIELD(PtrVector,Count,0x10); FIELD(PtrVector,Flags,0x14); static_assert(sizeof(PtrVector)==0x18);
template<class T> std::int32_t Capacity(const Dynamic<T>* v) { return static_cast<std::int32_t>(v->Flags<<1)>>1; }
template<class T> void Set_Capacity(Dynamic<T>* v,std::int32_t n) { v->Flags=(v->Flags&0x80000000u)|(static_cast<std::uint32_t>(n)&0x7fffffffu); }
std::size_t Bytes(std::uint64_t n,std::size_t stride,std::size_t cookie=0) {
    constexpr auto limit=std::numeric_limits<std::uint64_t>::max();
    if(n>limit/stride) return limit; const auto bytes=n*stride; return bytes>limit-cookie ? limit : bytes+cookie;
}
// alRenderableMesh::SubMesh, populated by 14014c970 using 14013dfa0/14013e010.
struct Submesh { void* Mesh; void* Material; }; FIELD(Submesh,Mesh,0); FIELD(Submesh,Material,8); static_assert(sizeof(Submesh)==16);
// alD3dTexture2D, constructors 140185d30/14018d6f0.
struct Texture2D { void* VTable; std::uint8_t Gap08[8]; void* MemberVTable; std::uint8_t Gap18[0x60]; IDirect3DTexture9* Texture; std::uint8_t Flag; };
FIELD(Texture2D,VTable,0); FIELD(Texture2D,MemberVTable,0x10); FIELD(Texture2D,Texture,0x78); FIELD(Texture2D,Flag,0x80);
// TargetingHUD reticles; 14003ed90 creates each TextureRectClass via 14025ff10.
struct TargetState { std::uint8_t Gap[0x4d]; std::uint8_t Hidden; }; FIELD(TargetState,Hidden,0x4d);
struct Target { std::uint8_t Gap[0x20]; TargetState* State; float Value; }; FIELD(Target,State,0x20); FIELD(Target,Value,0x28);
struct Reticle { Target* Object; void* Rectangle; std::uint8_t Unknown[16]; }; FIELD(Reticle,Object,0); FIELD(Reticle,Rectangle,8); static_assert(sizeof(Reticle)==32);
struct ReticleOwner { std::uint8_t Gap[0x868]; Dynamic<Reticle> Reticles; std::uint8_t Active; std::uint8_t Gap881[3]; std::uint32_t TargetID; };
FIELD(ReticleOwner,Reticles,0x868); FIELD(ReticleOwner,Active,0x880); FIELD(ReticleOwner,TargetID,0x884);
struct RegistryMode { std::uint8_t Gap[0x18]; void* Registry; }; FIELD(RegistryMode,Registry,0x18);
// GUIGadgetCustomImageClass ctor 1401ea7f0 constructs TextureRectClass at +98.
struct Rectangle { void* VTable; std::uint8_t Body[0x88]; }; FIELD(Rectangle,VTable,0); static_assert(sizeof(Rectangle)==0x90);
struct CustomImage { std::uint8_t Gap[0x98]; std::uint8_t RectanglePrefix[0x78]; void* Texture; std::uint8_t Gap118[0x10]; float Color[4]; Rectangle* First; Rectangle* Last; };
FIELD(CustomImage,RectanglePrefix,0x98); FIELD(CustomImage,Texture,0x110); FIELD(CustomImage,Color,0x128); FIELD(CustomImage,First,0x138); FIELD(CustomImage,Last,0x140);
// Scene2dClass ctor 14025be50 installs six DrawPrimitiveClass* vectors.
struct Scene2D { void* VTable; float Time; std::uint8_t Gap[4]; PtrVector Layers[6]; }; FIELD(Scene2D,Time,8); FIELD(Scene2D,Layers,0x10);
// PacketClass ctor 14023bc40 installs RefCountClass at +60.
struct Membership { void* VTable; std::uint8_t Gap[8]; void* ReferenceVTable; }; FIELD(Membership,ReferenceVTable,0x10);
struct Packet { std::uint8_t Gap[0x50]; Membership Member; }; FIELD(Packet,Member,0x50);
struct Link { Link* Next; Link* Previous; void* Owner; Membership* Value; }; FIELD(Link,Next,0); FIELD(Link,Previous,8); FIELD(Link,Owner,0x10); FIELD(Link,Value,0x18);
struct PacketList { void* VTable; Link Sentinel; std::uint8_t Gap28[8]; std::int32_t Count; }; FIELD(PacketList,Sentinel,8); FIELD(PacketList,Count,0x30);
struct PacketPool { std::int32_t PacketSize; std::uint8_t Gap04[4]; std::uint8_t FreeList[0x48]; std::uint8_t UsedList[0x48]; void* Storage; CRITICAL_SECTION Lock; };
FIELD(PacketPool,PacketSize,0); FIELD(PacketPool,FreeList,8); FIELD(PacketPool,UsedList,0x50); FIELD(PacketPool,Storage,0x98); FIELD(PacketPool,Lock,0xa0);
// Cursor record stride 0x50, array begins at +10 (140263070).
struct CursorTexture { std::uint8_t Gap[0x10]; void* Native; }; FIELD(CursorTexture,Native,0x10);
struct CursorEntry { std::uint8_t Gap[0x28]; std::uint32_t X,Y; std::uint8_t Gap30[8]; CursorTexture** Texture; std::uint8_t Gap40[0xc]; std::uint32_t Value; };
FIELD(CursorEntry,X,0x28); FIELD(CursorEntry,Y,0x2c); FIELD(CursorEntry,Texture,0x38); FIELD(CursorEntry,Value,0x4c); static_assert(sizeof(CursorEntry)==0x50);
struct CursorOwner { std::uint8_t Enabled; std::uint8_t Gap01[7]; CursorTexture* Current; CursorEntry Entries[53]; std::uint32_t Reset,Value; std::int32_t Index; std::uint8_t Gap10ac[4]; void* Rectangle; std::uint8_t Gap10b8[2]; std::uint8_t Hardware,Active; std::uint8_t Gap10bc[2]; std::uint8_t Pending,Gap10bf; std::int32_t PendingIndex; };
FIELD(CursorOwner,Enabled,0); FIELD(CursorOwner,Current,8); FIELD(CursorOwner,Entries,0x10); FIELD(CursorOwner,Reset,0x10a0); FIELD(CursorOwner,Value,0x10a4); FIELD(CursorOwner,Index,0x10a8); FIELD(CursorOwner,Rectangle,0x10b0); FIELD(CursorOwner,Hardware,0x10ba); FIELD(CursorOwner,Active,0x10bb); FIELD(CursorOwner,Pending,0x10be); FIELD(CursorOwner,PendingIndex,0x10c0);
struct SharedBlock { std::int32_t Size; std::uint32_t State[5]; }; FIELD(SharedBlock,Size,0); FIELD(SharedBlock,State,4); static_assert(sizeof(SharedBlock)==0x18);
struct SharedMapping { HANDLE Mapping,Mutex; SharedBlock* View; }; FIELD(SharedMapping,Mapping,0); FIELD(SharedMapping,Mutex,8); FIELD(SharedMapping,View,0x10);
#undef FIELD
}
namespace leaf {
void Resize_Texture_References_PO(void* self,std::int32_t count,std::uint8_t setCount,std::uint8_t copyOld) {
    engine::graphics::Resize_Texture_References(self,count,setCount,copyOld);
}
REIMPL_REPLACE(0x140047c20,leaf::Resize_Texture_References_PO);
void Resize_Submeshes_PO(void* self,std::int32_t count,std::uint8_t setCount,std::uint8_t copyOld) { engine::graphics::Resize_Submeshes(self,count,setCount,copyOld); }
void* Register_Event_Factory_PO(void*,void* factory) { return events::Register_Factory(static_cast<events::Factory*>(factory)); }
REIMPL_REPLACE(0x140512930,leaf::Register_Event_Factory_PO);
bool Create_IPC_Mapping_PO(const char* name,void* mapping,std::int32_t bytes) {
    if(engine::development::Current().Enabled){if(bytes<0)return false;return engine::development::Create_Mapping(name,*static_cast<engine::development::Mapping*>(mapping),static_cast<std::uint32_t>(bytes));}
    auto* out=static_cast<SharedMapping*>(mapping); if(out->View) return false;
    out->Mapping=(*reimpl::at<HANDLE(WINAPI*)(HANDLE,LPSECURITY_ATTRIBUTES,DWORD,DWORD,DWORD,LPCSTR)>(reimpl::Import::KERNEL32_CreateFileMappingA))(INVALID_HANDLE_VALUE,nullptr,PAGE_READWRITE,0,static_cast<DWORD>(bytes)+0x18u,name);
    if(!out->Mapping) return false;
    out->View=static_cast<SharedBlock*>((*reimpl::at<LPVOID(WINAPI*)(HANDLE,DWORD,DWORD,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_MapViewOfFile))(out->Mapping,FILE_MAP_WRITE,0,0,0));
    auto close=[](HANDLE h) { return (*reimpl::at<BOOL(WINAPI*)(HANDLE)>(reimpl::Import::KERNEL32_CloseHandle))(h); };
    if(!out->View) { close(out->Mapping); return false; }
    char buffer[512]; buffer[0]=0; const auto* suffix=*reimpl::at<const char*>(0x140a14af8); const auto size=std::strlen(name)+1+std::strlen(suffix);
    if(size<sizeof(buffer)) {
        reimpl::original<int(*)(char*,std::size_t,const char*,std::size_t)>(0x140785ee0)(buffer,size,name,std::strlen(name));
        suffix=*reimpl::at<const char*>(0x140a14af8);
        reimpl::original<int(*)(char*,std::size_t,const char*,std::size_t)>(0x140785df0)(buffer,size,suffix,std::strlen(suffix));
        out->Mutex=(*reimpl::at<HANDLE(WINAPI*)(LPSECURITY_ATTRIBUTES,BOOL,LPCSTR)>(reimpl::Import::KERNEL32_CreateMutexA))(nullptr,FALSE,buffer);
        const auto error=(*reimpl::at<DWORD(WINAPI*)()>(reimpl::Import::KERNEL32_GetLastError))();
        if(out->Mutex) { if(error!=ERROR_ALREADY_EXISTS) { auto* view=out->View; view->Size=bytes; for(auto& value:view->State) value=0; out->View=view; } return true; }
    }
    (*reimpl::at<BOOL(WINAPI*)(LPCVOID)>(reimpl::Import::KERNEL32_UnmapViewOfFile))(out->View); close(out->Mapping); return false;
}
REIMPL_REPLACE(0x1402019b0,leaf::Create_IPC_Mapping_PO);
void* Hit_Test_Reticle_PO(void* self,const float* point) {
    auto* owner=static_cast<ReticleOwner*>(self); if(!owner->Active) return nullptr; auto* mode=*engine::modes::Manager_Field<RegistryMode*,0x38>();
    if(!collision::Find_Object_By_Id(mode->Registry,owner->TargetID)) return nullptr;
    const auto width=Read_First_Of_Zeroed_Pair(); const float x=point[0]/static_cast<float>(width);
    const auto height=Read_Second_Of_Zeroed_Pair(); const auto count=owner->Reticles.Count; const float y=point[1]/static_cast<float>(height);
    // TextureRectClass slots 14..17: float(this), 1401cec80/90/70/40.
    using Get=float(*)(void*);
    for(std::int32_t i=0;i<count;++i) {
        void* r=owner->Reticles.Data[i].Rectangle; if(!(x>=Slot<Get>(r,14)(r))) continue;
        r=owner->Reticles.Data[i].Rectangle; if(!(y>=Slot<Get>(r,15)(r))) continue;
        r=owner->Reticles.Data[i].Rectangle; const float w=Slot<Get>(r,16)(r); const float left=Slot<Get>(r,14)(r); if(!(left+w>x)) continue;
        r=owner->Reticles.Data[i].Rectangle; const float h=Slot<Get>(r,17)(r); const float top=Slot<Get>(r,15)(r); if(!(top+h>y)) continue;
        auto* target=owner->Reticles.Data[i].Object; if(target->State && target->State->Hidden==1 && 0.0f>=target->Value) continue; return owner->Reticles.Data[i].Object;
    } return nullptr;
}
REIMPL_REPLACE(0x14003fe80,leaf::Hit_Test_Reticle_PO);
void Set_Custom_Image_PO(void* self,void* texture,const float* color,std::int32_t layer,std::uint8_t opaque) {
    engine::ui::Set_Custom_Image(self,texture,color,static_cast<std::uint32_t>(layer),opaque);
}
REIMPL_REPLACE(0x1401eb330,leaf::Set_Custom_Image_PO);


} // namespace leaf

