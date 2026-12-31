#include "game/statics/tiny_templates.hpp"
#include "game/modes/manager.hpp"
#include "game/net/connection.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
// Recovery group pt; partial layouts follow the original instructions.
#include "core/hook.hpp"
#include "game/leaf/leaf_lw/leaf_api_lw.hpp"
#include "leaf_api_pt.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_pk/leaf_api_pk.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/root_class.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/net/bit_stream.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include <windows.h>
#include <d3d9.h>
#include "game/render/frame_tape.hpp"
#include "game/render/material_frame.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/video/hud_hint.hpp"
#include <wrl/client.h>
#include <stdexcept>
#include <cstdio>
#include "game/application/development_session.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
template<class F> F Slot(void* p,std::size_t n) { return (*reinterpret_cast<F* const*>(p))[n]; }
// std heap record; the move helper establishes the 0x1a8 stride.
struct InspectRecord { std::uint8_t Storage[0x1a8]; };
static_assert(sizeof(InspectRecord)==0x1a8); FIELD(InspectRecord,Storage,0);
// alD3dTexture2D: native texture, lock state and D3DLOCKED_RECT (14018dbc0).
struct Texture { std::uint8_t Pad[0x78]; IDirect3DTexture9* Native; std::uint8_t Locked; std::uint8_t Pad81[7]; D3DLOCKED_RECT Rect; };
FIELD(Texture,Native,0x78); FIELD(Texture,Locked,0x80); FIELD(Texture,Rect,0x88);
// Ice render callback owner; 140193b40 uses this same alD3dEffect.
struct EffectOwner { std::uint8_t Pad[0xa8]; void* Effect; std::uint8_t Padb0[8]; std::int32_t TextureIndex; };
FIELD(EffectOwner,Effect,0xa8); FIELD(EffectOwner,TextureIndex,0xb8);
// GUIGadgetEditboxClass selection fields, 1401f4180.
struct Editbox { std::uint8_t Pad[0x298]; wchar_t* Text; std::uint8_t Pad2a0[4]; std::int32_t Length; std::uint8_t Pad2a8[0x1c]; std::int32_t Anchor; std::uint8_t Pad2c8[4]; std::int32_t Caret; };
FIELD(Editbox,Text,0x298); FIELD(Editbox,Length,0x2a4); FIELD(Editbox,Anchor,0x2c4); FIELD(Editbox,Caret,0x2cc);
// DynamicVectorClass storage: high capacity bit selects the process heap.
struct DynamicStorage { void* Data; std::int32_t Count; std::uint32_t Capacity; };
FIELD(DynamicStorage,Data,0); FIELD(DynamicStorage,Count,8); FIELD(DynamicStorage,Capacity,0xc);
struct DynamicRecord { std::uint8_t Pad[8]; DynamicStorage Storage; };
FIELD(DynamicRecord,Storage,8); static_assert(sizeof(DynamicRecord)==0x18);
struct VectorOwner { DynamicRecord Records[8]; std::uint8_t Enabled; };
FIELD(VectorOwner,Records,0); FIELD(VectorOwner,Enabled,0xc0);
// GameObjectTypeClass movement coefficients read by 140372ae0 / 140373080.
struct MovementType { std::uint8_t Pad[0x370]; float Scale; std::uint8_t Pad374[8]; float Speed; std::uint8_t Pad380[0x44]; float Factor; std::uint8_t Pad3c8[0x290]; float Duration; };
FIELD(MovementType,Scale,0x370); FIELD(MovementType,Speed,0x37c); FIELD(MovementType,Factor,0x3c4); FIELD(MovementType,Duration,0x658);
// TextureRectClass embedded draw primitives, constructed by 14025ff10.
struct RectObject { std::uint8_t Storage[0x90]; };
static_assert(sizeof(RectObject)==0x90); FIELD(RectObject,Storage,0);
struct ScrollOwner { std::uint8_t Pad[0x30]; std::int32_t Kind; std::uint8_t Pad34[0x7c]; float XOffset,YOffset,XRange,YRange; std::uint8_t Padc0[0x38]; RectObject Thumb; std::uint8_t Pad188[0x90]; RectObject Horizontal; RectObject Vertical; };
FIELD(ScrollOwner,Kind,0x30); FIELD(ScrollOwner,XOffset,0xb0); FIELD(ScrollOwner,YOffset,0xb4); FIELD(ScrollOwner,XRange,0xb8); FIELD(ScrollOwner,YRange,0xbc); FIELD(ScrollOwner,Thumb,0xf8); FIELD(ScrollOwner,Horizontal,0x218); FIELD(ScrollOwner,Vertical,0x2a8);
// TextureRectClass slots 14..17: 1401cec80/90/70/40, float(this).
float RectValue(void* rect,std::size_t slot) { return Slot<float(*)(void*)>(rect,slot)(rect); }
// GUIGadgetIMEEditboxClass: DrawPrimitiveClass subobjects constructed by
// 1401e4040 (+240) and 1401f3100 (+2d8).
struct EditStyleExact { std::uint8_t Pad[0xc4]; float Color[4]; std::uint8_t Padd4[0x16c]; std::uint8_t Selection[0x80]; std::uint8_t Enabled; std::uint8_t Pad2c1[0x17]; RectObject Background; };
FIELD(EditStyleExact,Color,0xc4); FIELD(EditStyleExact,Selection,0x240); FIELD(EditStyleExact,Enabled,0x2c0); FIELD(EditStyleExact,Background,0x2d8);
struct ObjectList { std::uint8_t Pad[0x38]; void** Objects; std::int32_t Count; };
FIELD(ObjectList,Objects,0x38); FIELD(ObjectList,Count,0x40);
// BehaviorClass slots 23/24. Base 1404c30a0/b0 and overrides in
// DeployTroopers, Lure, SelfDestruct, Landing, Weapon read only this;
// returns are integer/residual rax, never xmm0 (CODEX_INDIRECT rule 5).
std::uintptr_t Counter(void* behavior,std::size_t slot) { return Slot<std::uintptr_t(*)(void*)>(behavior,slot)(behavior); }
// SceneClass slots 6 / 15: 140267c10 and SimpleSceneClass 1401cec50 /
// RtsSceneClass 1402734b0. alSimpleScene slot 22: 1401b3540.
std::uintptr_t RemoveSceneObject(void* scene,void* object) { return Slot<std::uintptr_t(*)(void*,void*)>(scene,6)(scene,object); }
void* NativeScene(void* scene) { return Slot<void*(*)(void*)>(scene,15)(scene); }
std::uintptr_t RemoveRenderable(void* scene,void* object) { return Slot<std::uintptr_t(*)(void*,void*)>(scene,22)(scene,object); }
// ModelClass/LineSubClass RefCountClass slot 1, 1401f92c0 (and RootClass
// forwarding 140340890): this only, 32-bit reference count.
std::uint32_t Release(void* object) { return Slot<std::uint32_t(*)(void*)>(object,1)(object); }
struct ModeFields { std::uint8_t Pad[0x338]; void* ReferenceList; };
FIELD(ModeFields,ReferenceList,0x338);
struct SelectionHolder { std::uint8_t Pad[0x850]; void* Land; void* Space; };
FIELD(SelectionHolder,Land,0x850); FIELD(SelectionHolder,Space,0x858);
struct SelectionData { std::uint8_t Pad[0x10]; void* Model; void* Line; void* Reference; void* ModelRenderable; void* Renderable; };
FIELD(SelectionData,Model,0x10); FIELD(SelectionData,Line,0x18); FIELD(SelectionData,Reference,0x20); FIELD(SelectionData,ModelRenderable,0x28); FIELD(SelectionData,Renderable,0x30);
struct World { std::uint8_t Pad[0x20]; void* Mode; };
FIELD(World,Mode,0x20);
struct SelectedObject { std::uint8_t Pad[0xb0]; SelectionData* Selection; std::uint8_t Padb8[0x200]; World* Owner; };
FIELD(SelectedObject,Selection,0xb0); FIELD(SelectedObject,Owner,0x2b8);
void* ObjectScene(SelectedObject* object) { void* mode=object->Owner->Mode; return Slot<void*(*)(void*)>(mode,32)(mode); } // GameModeClass slot 32, 1403b81a0 / 1404b2070.
struct AttachmentType { std::uint8_t Pad[0x23ec]; float Radius; };
FIELD(AttachmentType,Radius,0x23ec);
struct AttachedObject { std::uint8_t Pad[0x298]; AttachmentType* Type; void* Model; std::uint8_t Pad2a8[0x38]; AttachedObject* Parent; std::uint8_t Pad2e8[0x10]; void* Attachment; std::uint8_t Pad300[0x28]; std::int32_t Children; };
FIELD(AttachedObject,Type,0x298); FIELD(AttachedObject,Model,0x2a0); FIELD(AttachedObject,Parent,0x2e0); FIELD(AttachedObject,Attachment,0x2f8); FIELD(AttachedObject,Children,0x328);
struct ConnectionState { std::uint8_t Pad[8]; void* Connection; std::int32_t State; };
FIELD(ConnectionState,Connection,8); FIELD(ConnectionState,State,0x10);
// BaseComponentClass pointers in the tactical interface; slot 15 (14034cda0 /
// ShellComponentClass 14034cdb0) takes a bool and has residual integer rax.
struct TacticalComponents { std::uint8_t Pad[0x2070]; void* First; void* Third; void* Second; void* Fourth; std::uint64_t State; std::uint64_t Target; std::uint8_t Pad20a0[0xc]; std::uint8_t Active; };
FIELD(TacticalComponents,First,0x2070); FIELD(TacticalComponents,Third,0x2078); FIELD(TacticalComponents,Second,0x2080); FIELD(TacticalComponents,Fourth,0x2088); FIELD(TacticalComponents,State,0x2090); FIELD(TacticalComponents,Target,0x2098); FIELD(TacticalComponents,Active,0x20ac);
struct ComponentPositions { std::uint8_t Pad[0x10dc]; float Second[3]; float First[3]; };
FIELD(ComponentPositions,Second,0x10dc); FIELD(ComponentPositions,First,0x10e8);
std::uintptr_t DisableComponent(void* p) { return Slot<std::uintptr_t(*)(void*,bool)>(p,15)(p,true); }
float LimitedSpeed(MovementType* type,void* object) {
    if(!object) return type->Speed;
    // GameObjectClass/IRootClass slot 2, 140395ac0: interface id -> pointer.
    void* team=static_cast<IRootClass*>(object)->Get_Interface(0x16);
    if(!team) return type->Speed;
    const float minimum=collision::Interface_Minimum_Member_Speed(team);
    const float speed=type->Speed;
    return speed<minimum ? speed : minimum; // minss operand order, including NaNs.
}
}
namespace leaf {
void* Adjust_Inspect_Heap_PT(void* base,std::int64_t hole,std::int64_t count,void* value,bool (*compare)(void*,void*)) {
    auto* records=static_cast<InspectRecord*>(base);
    const auto top=hole; const auto lastParent=(count-1)>>1;
    auto child=hole;
    while(child<lastParent) {
        child=child*2+2;
        if(compare(records+child,records+child-1)) --child;
        Move_Inspect_Record_OW(records+hole,records+child); hole=child;
    }
    if(child==lastParent && (count&1)==0) {
        Move_Inspect_Record_OW(records+hole,records+count-1); hole=count-1;
    }
    return Sift_Inspect_Record_Up_PK(base,hole,top,value,compare);
}
REIMPL_REPLACE(0x14010d830,leaf::Adjust_Inspect_Heap_PT);
// This caller is inside video::Update on the owner. A decoder may only
// overwrite dirty pixels, so seed the packet from the last completed frame.
// Queue the upload at the original UI layer boundary, outside reusable world
// commands. Earlier draws still see the old texture.
bool Record_Bar_Frame_PT(void* texture,void* bink,unsigned width,unsigned height) {
    namespace frames=engine::graphics::frames;
    auto* tape=frames::capturing;
    if(!tape||frames::awaiting||tape->view_open||(tape->world.before&&!tape->world.through)||
       !texture||!bink||!width||!height||!Recordable_Bar_Loop_WL(engine::ui::Peek_Command_Bar(),true))
        return false;
    const auto& movie=*engine::video::Field<engine::video::Playback_State,0x140b30688>();
    auto* t=static_cast<Texture*>(texture);
    if(movie.Handle!=bink||movie.Texture!=texture||t->Locked||!t->Native)return false;
    Microsoft::WRL::ComPtr<IDirect3DTexture9> target=t->Native;
    D3DSURFACE_DESC desc{};
    if(target->GetLevelCount()!=1||FAILED(target->GetLevelDesc(0,&desc))||
       desc.Pool!=D3DPOOL_MANAGED||desc.Usage||width>desc.Width||height>desc.Height||
       (desc.Format!=D3DFMT_X8R8G8B8&&desc.Format!=D3DFMT_A8R8G8B8))return false;

    D3DLOCKED_RECT source{};
    if(FAILED(target->LockRect(0,&source,nullptr,D3DLOCK_READONLY)))return false;
    const std::size_t row=std::size_t(desc.Width)*4, stride=source.Pitch>0?source.Pitch:0;
    const auto rows=desc.Height;
    const auto bytes=stride*rows; // pitch and height are at most 32 bits each
    auto* pixels=source.pBits&&stride>=row&&bytes<=4*1024*1024?
        static_cast<std::byte*>(tape->Space(bytes)):nullptr;
    if(pixels){
        const auto* prior=static_cast<const std::byte*>(source.pBits);
        for(unsigned y=0;y<rows;++y)std::memcpy(pixels+y*stride,prior+y*stride,row);
    }
    if(FAILED(target->UnlockRect(0)))throw std::runtime_error("Failed to release movie staging lock");
    if(!pixels)return false;

    // The frame slot owns both the bytes and the COM pin through retirement.
    // Preflight the command before asking Bink for its single copy.
    static const bool audit=engine::development::Background()&&engine::development::Current().Installed&&
        engine::development::Environment("EAW_FORK_SCOUT_ROUNDTRIP")=="1";
    if(!tape->Push("MovieUpload",[target,pixels,stride,row,rows,verify=audit](IDirect3DDevice9*) noexcept -> HRESULT {
        D3DLOCKED_RECT dest{};
        const auto hr=target->LockRect(0,&dest,nullptr,0);
        if(FAILED(hr))return hr;
        const bool valid=dest.pBits&&dest.Pitch>0&&std::size_t(dest.Pitch)>=row;
        if(valid){
            auto* out=static_cast<std::byte*>(dest.pBits);
            for(unsigned y=0;y<rows;++y)
                std::memcpy(out+std::size_t(y)*dest.Pitch,pixels+y*stride,row);
        }
        const auto done=target->UnlockRect(0);
        if(FAILED(done))return done;
        if(!valid)return D3DERR_INVALIDCALL;
        if(!verify)return done;
        // Private correctness run only. Compare the native managed bytes
        // before allowing any later UI draw to use the upload.
        D3DLOCKED_RECT check{};
        const auto read=target->LockRect(0,&check,nullptr,D3DLOCK_READONLY);
        if(FAILED(read))return read;
        bool equal=check.pBits&&check.Pitch>0&&std::size_t(check.Pitch)>=row;
        const auto* stored=static_cast<const std::byte*>(check.pBits);
        for(unsigned y=0;equal&&y<rows;++y)
            equal=std::memcmp(stored+std::size_t(y)*check.Pitch,pixels+y*stride,row)==0;
        const auto close=target->UnlockRect(0);
        if(FAILED(close))return close;
        return equal?S_OK:E_FAIL;
    }))return false;
    using Copy=std::int32_t(*)(void*,void*,std::int32_t,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t);
    (*reimpl::at<Copy>(reimpl::Import::bink2w64_BinkCopyToBuffer))(bink,pixels,source.Pitch,rows,0,0,5);
    const bool world_clear=tape->paid_sequence && tape->tick_material && tape->world.through &&
        engine::graphics::materials::Excludes_Texture(tape->tick_material.get(),target.Get());
    const bool sky_clear=world_clear && tape->sky_material && tape->sky_geometry &&
        engine::graphics::materials::Excludes_Texture(tape->sky_material.get(),target.Get());
    tape->Movie_Write(world_clear,sky_clear);
    if(audit)std::fprintf(stderr,"Fork movie upload serial=%llu generation=%llu width=%u height=%u bytes=%zu\n",
                 tape->serial,tape->generation,width,height,bytes);
    return true;
}
std::uintptr_t Copy_Bink_To_Texture_PT(void* self,void* bink) {
    if(!bink) return 0;
    auto* t=static_cast<Texture*>(self); D3DSURFACE_DESC desc;
    // IDirect3DTexture9 slots 17 GetLevelDesc, 19 LockRect, 18 GetSurfaceLevel,
    // 20 UnlockRect. Surface slot 2 is IUnknown::Release.
    engine::graphics::frames::Barrier("texture_write");
    auto result=t->Native->GetLevelDesc(0,&desc);
    if(result!=0) return static_cast<std::uint32_t>(result);
    // The supported decoder's recovered flag5 writes four bytes per pixel.
    // D3DX may substitute X8R8G8B8 for requested RGB24; refuse an actual
    // 24-bit target rather than writing past its row allocation.
    if(desc.Format!=D3DFMT_X8R8G8B8 && desc.Format!=D3DFMT_A8R8G8B8)return static_cast<std::uint32_t>(D3DERR_INVALIDCALL);
    result=t->Native->LockRect(0,&t->Rect,nullptr,0);
    if(result==0) t->Locked=1;
    else if(!t->Locked) return static_cast<std::uint32_t>(result);
    IDirect3DSurface9* surface=nullptr;
    result=t->Native->GetSurfaceLevel(0,&surface);
    if(result==0 && surface) {
        surface->Release();
        using Copy=std::int32_t(*)(void*,void*,std::int32_t,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t);
        (*reimpl::at<Copy>(reimpl::Import::bink2w64_BinkCopyToBuffer))(bink,t->Rect.pBits,t->Rect.Pitch,desc.Height,0,0,5);
    }
    result=t->Native->UnlockRect(0); t->Locked=0;
    return static_cast<std::uint32_t>(result);
}
REIMPL_REPLACE(0x14018ddc0,leaf::Copy_Bink_To_Texture_PT);
std::uintptr_t End_Ice_Effect_PT(void* self) {
    auto* s=static_cast<EffectOwner*>(self);
    // alD3dEffect slots 10/11, 1401ae540 / 1401ae560: this only;
    // rax may be HRESULT or residual integer, never xmm0.
    Slot<std::uintptr_t(*)(void*)>(s->Effect,10)(s->Effect);
    Slot<std::uintptr_t(*)(void*)>(s->Effect,11)(s->Effect);
    return Set_Effect_Texture_PG(s->Effect,s->TextureIndex,nullptr);
}
REIMPL_REPLACE(0x140193e00,leaf::End_Ice_Effect_PT);
std::uintptr_t Copy_Editbox_Selection_PT(void* self) {
    auto* s=static_cast<Editbox*>(self);
    if(s->Anchor==s->Caret) return static_cast<std::uint32_t>(s->Caret);
    const auto opened=(*reimpl::at<decltype(&OpenClipboard)>(reimpl::Import::USER32_OpenClipboard))(nullptr);
    if(!opened) return static_cast<std::uint32_t>(opened);
    (*reimpl::at<decltype(&EmptyClipboard)>(reimpl::Import::USER32_EmptyClipboard))();
    const auto bytes=static_cast<std::uint64_t>(static_cast<std::int64_t>(s->Length))*2+2;
    auto memory=(*reimpl::at<decltype(&GlobalAlloc)>(reimpl::Import::KERNEL32_GlobalAlloc))(2,bytes);
    if(!memory) return static_cast<std::uint32_t>((*reimpl::at<decltype(&CloseClipboard)>(reimpl::Import::USER32_CloseClipboard))());
    auto* out=static_cast<wchar_t*>((*reimpl::at<decltype(&GlobalLock)>(reimpl::Import::KERNEL32_GlobalLock))(memory));
    if(out) {
        const auto a=s->Anchor,b=s->Caret; const auto high=a>b?a:b,low=a<b?a:b;
        const auto length=static_cast<std::int32_t>(static_cast<std::uint32_t>(high)-static_cast<std::uint32_t>(low));
        if(length>0) std::memmove(out,s->Text+low,static_cast<std::size_t>(length)*2);
        out[length]=0;
        (*reimpl::at<decltype(&GlobalUnlock)>(reimpl::Import::KERNEL32_GlobalUnlock))(memory);
    }
    // A successful transfer makes Windows the sole owner of the allocation.
    const auto transferred=out ? SetClipboardData(CF_UNICODETEXT,memory) : nullptr;
    CloseClipboard();
    if(!transferred)GlobalFree(memory);
    return 0;
}
REIMPL_REPLACE(0x1401f4180,leaf::Copy_Editbox_Selection_PT);
void Clear_Eight_Dynamic_Vectors_PT(void* self) {
    auto* s=static_cast<VectorOwner*>(self); s->Enabled=0;
    for(auto& record:s->Records) {
        auto& v=record.Storage;
        if(!v.Data) continue;
        if(v.Capacity&0x80000000u) {
            auto heap=(*reimpl::at<decltype(&GetProcessHeap)>(reimpl::Import::KERNEL32_GetProcessHeap))();
            (*reimpl::at<decltype(&HeapFree)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,v.Data);
        } else reimpl::call<void>(0x140769c94,v.Data);
        v.Capacity&=0x80000000u; v.Data=nullptr; v.Count=0;
    }
}
REIMPL_REPLACE(0x1404fc6e0,leaf::Clear_Eight_Dynamic_Vectors_PT);
float Movement_Time_Factor_PT(void* self,void* object) {
    auto* type=static_cast<MovementType*>(self);
    const float divisor=type->Duration*type->Scale;
    if(divisor==0.0f) return 1.0f; // .rdata 1407ffaf8
    const float speed=LimitedSpeed(type,object);
    return Adjust_Movement_Speed_PO(type,object,speed)/divisor;
}
REIMPL_REPLACE(0x140372ae0,leaf::Movement_Time_Factor_PT);
float Movement_Scaled_Factor_PT(void* self,void* object) {
    auto* type=static_cast<MovementType*>(self);
    const float speed=LimitedSpeed(type,object);
    const float adjusted=Adjust_Movement_Speed_PO(type,object,speed);
    const float base=type->Speed, factor=type->Factor;
    if(base==0.0f) return factor;
    return (adjusted/base)*factor;
}
REIMPL_REPLACE(0x140373080,leaf::Movement_Scaled_Factor_PT);
float* Clamp_Position_To_Mode_PT(void* self,float* point,void* object) {
    Resolve_Position_Reference_PK(self,point,object);
    float bounds[8]; // original local extends from rsp+20 through rsp+40.
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // GameModeClass slot 65: land 1403b8150 / space 1404d77e0,
    // six floats to output, output pointer returned. Galactic is zero stub.
    Slot<float*(*)(void*,float*)>(mode,65)(mode,bounds);
    float low=bounds[0]-bounds[3],high=bounds[0]+bounds[3];
    point[0]=low>point[0] ? low : (high<point[0] ? high : point[0]);
    low=bounds[1]-bounds[4]; high=bounds[1]+bounds[4];
    point[1]=low>point[1] ? low : (high<point[1] ? high : point[1]);
    const float z=point[2];
    const float bottom=(-5000.0f),top=(5000.0f);
    point[2]=bottom>z ? bottom : (top<z ? top : z);
    return point;
}
REIMPL_REPLACE(0x140583150,leaf::Clamp_Position_To_Mode_PT);
float Scroll_Progress_PT(void* self) {
    auto* s=static_cast<ScrollOwner*>(self); float value;
    if(s->Kind==6) {
        value=RectValue(&s->Thumb,14)-s->XOffset;
        value=value-RectValue(&s->Horizontal,14);
        const float width=RectValue(&s->Thumb,16);
        value=value/(s->XRange-width);
    } else {
        value=RectValue(&s->Thumb,15);
        value=value-RectValue(&s->Vertical,15);
        const float offset=s->YOffset;
        const float height=RectValue(&s->Thumb,17);
        value=(value-offset)/(s->YRange-height);
    }
    if(!(value>0.0f)) return 0.0f;
    return value<1.0f ? value : 1.0f;
}
REIMPL_REPLACE(0x1401d5d00,leaf::Scroll_Progress_PT);
std::uintptr_t Set_Editbox_Selection_Style_PT(void* self,std::uint8_t enabled) {
    auto* s=static_cast<EditStyleExact*>(self); s->Enabled=enabled;
    // DrawPrimitiveClass slot 5 (14026f7d0): color pointer, residual rax;
    // slots 4/2 (14026f820 / 14026f360): two float arguments.
    if(enabled) {
        float color[4]; Float4_Set_One(color); color[3]=0.0f;
        const auto result=Slot<std::uintptr_t(*)(void*,const float*)>(s->Selection,5)(s->Selection,color);
         // folded no-op destructor
        return result;
    }
    Slot<std::uintptr_t(*)(void*,const float*)>(s->Selection,5)(s->Selection,s->Color);
    auto setSize=Slot<std::uintptr_t(*)(void*,float,float)>(s->Selection,4);
    const float height=RectValue(&s->Background,17),width=RectValue(&s->Background,16);
    setSize(s->Selection,width,height);
    auto setPosition=Slot<std::uintptr_t(*)(void*,float,float)>(s->Selection,2);
    const float y=RectValue(&s->Background,15),x=RectValue(&s->Background,14);
    return setPosition(s->Selection,x,y);
}
REIMPL_REPLACE(0x1401f54b0,leaf::Set_Editbox_Selection_Style_PT);
std::uintptr_t Set_Object_List_Counters_PT(void* self,std::uint8_t down) {
    auto* list=static_cast<ObjectList*>(self); std::uintptr_t result=0;
    for(std::int32_t i=0;i<list->Count;++i) {
        result=reinterpret_cast<std::uintptr_t>(list->Objects);
        void* object=list->Objects[i]; if(!object) continue;
        if(down==1) reimpl::original<void(*)(void*)>(0x140393b20)(object);
        else Clear_Byte_6c_For_Kinds_5_To_10_Entry(object);
        for(std::int32_t id=9;id<=10;++id) {
            void* behavior=static_cast<IRootClass*>(object)->Get_Interface(id);
            result=reinterpret_cast<std::uintptr_t>(behavior);
            if(behavior) result=Counter(behavior,down==1 ? 23 : 24);
        }
    }
    return result;
}
REIMPL_REPLACE(0x14033ff50,leaf::Set_Object_List_Counters_PT);
std::uintptr_t Set_Object_Behavior_Counters_PT(void* self,std::uint8_t up,std::uint8_t locomotor) {
    auto* root=static_cast<IRootClass*>(self);
    void* behavior=root->Get_Interface(1);
    if(behavior && locomotor==1) {
        // LocomotorBehaviorClass slots 64/65, 14042d000 / 14042ce70:
        // this only; integer/residual rax. Fleet uses no-op 14001fa90.
        Counter(behavior,up==locomotor ? 64 : 65);
    }
    std::uintptr_t result=0;
    const std::int32_t ids[]={9,10,11,7,32};
    for(const auto id:ids) {
        behavior=root->Get_Interface(id); result=reinterpret_cast<std::uintptr_t>(behavior);
        if(behavior) result=Counter(behavior,up==1 ? 24 : 23);
    }
    return result;
}
REIMPL_REPLACE(0x1406331e0,leaf::Set_Object_Behavior_Counters_PT);
std::uintptr_t Send_Connection_State_Packet_PT(void*,void* state) {
    auto* s=static_cast<ConnectionState*>(state);
    auto* packet=static_cast<BitStreamClass*>(Acquire_Packet_PO(net::Primary_Packet_Pool(),0));
    if(!packet) return 0;
    // PacketClass inherits BitStreamClass: primary slot 0 is Reset, not AddRef.
    packet->Reset();
    net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind13),packet);
    packet->Write_Bits(1,32);
    const bool result=leaf::Query_Connection_Reliable(s->Connection,packet,nullptr);
    s->State=3; return result;
}
REIMPL_REPLACE(0x14024ffd0,leaf::Send_Connection_State_Packet_PT);
std::uintptr_t Reset_Tactical_Components_PT(void* self) {
    auto* s=static_cast<TacticalComponents*>(self); s->Active=0; s->Target=0; s->State=0;
    std::uintptr_t result=0;
    if(s->First) result=DisableComponent(s->First);
    if(s->Second) result=DisableComponent(s->Second);
    if(s->Third) result=DisableComponent(s->Third);
    if(s->Fourth) return DisableComponent(s->Fourth);
    return result;
}
REIMPL_REPLACE(0x1402f8d00,leaf::Reset_Tactical_Components_PT);
std::uintptr_t Set_Tactical_Component_Positions_PT(void* self) {
    auto* s=static_cast<ComponentPositions*>(self); const float scale[3]={1.0f,1.0f,1.0f};
    void* component=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x27d));
    std::uintptr_t result=reinterpret_cast<std::uintptr_t>(component);
    // BaseComponentClass slot 25: no-op 14001fa90, ShellComponentClass
    // 140353730 uses position/scale pointer arguments; residual integer rax.
    if(component) { Slot<std::uintptr_t(*)(void*,const float*,const float*)>(component,25)(component,s->First,scale); DisableComponent(component); }
    component=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x294)); result=reinterpret_cast<std::uintptr_t>(component);
    if(component) { Slot<std::uintptr_t(*)(void*,const float*,const float*)>(component,25)(component,s->Second,scale); result=DisableComponent(component); }
    return result;
}
REIMPL_REPLACE(0x1402fcc10,leaf::Set_Tactical_Component_Positions_PT);
std::uintptr_t Remove_Attached_Model_PT(void* self) {
    auto* s=static_cast<AttachedObject*>(self);
    void* scene=reinterpret_cast<void*>(GameObjectClass_Get_Render_Scene_OZ(self));
    if(!s->Model) return reinterpret_cast<std::uintptr_t>(scene);
    if(!s->Parent) return scene ? RemoveSceneObject(scene,s->Model) : 0;
    if(s->Parent->Model) {
        void* hierarchy=game::Get_Hierarchy_Model(s->Parent->Model);
        if(hierarchy) {
            void* renderable=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(s->Model));
            if(!alHModel_Remove_Child_PN(hierarchy,renderable)) RemoveSceneObject(scene,s->Model);
        }
    }
    if(s->Parent && s->Type->Radius>0.0f) --s->Parent->Children;
    s->Parent=nullptr; s->Attachment=nullptr; return 0;
}
REIMPL_REPLACE(0x1403a5840,leaf::Remove_Attached_Model_PT);
std::uintptr_t Release_Mode_Selection_PT(void* self) {
    auto* s=static_cast<SelectionHolder*>(self);
    if(!s->Land && !s->Space) return 0;
    auto* mode=game::Active_Game_Mode();
    std::int32_t kind,fallback;
    if(mode) {
        kind=static_cast<std::int32_t>(mode->Get_Sub_Mode_Type());
        mode=game::Active_Game_Mode(); fallback=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    } else { fallback=*engine::modes::Manager_Field<std::int32_t,0x1c>(); kind=fallback; }
    std::uintptr_t result=static_cast<std::uint32_t>(fallback);
    if(kind==1) {
        if(!mode || !s->Land) return result;
        auto* fields=reinterpret_cast<ModeFields*>(mode);
        if(fields->ReferenceList) result=Remove_Reference_NT(fields->ReferenceList,s->Land);
        if(s->Land) { result=Release(s->Land); s->Land=nullptr; }
        return result;
    }
    if(mode) { result=static_cast<std::uint32_t>(mode->Get_Sub_Mode_Type()); mode=game::Active_Game_Mode(); }
    if(result!=2 || !mode || !s->Space) return result;
    void* scene=Slot<void*(*)(void*)>(mode,32)(mode);
    result=RemoveRenderable(NativeScene(scene),s->Space);
    if(s->Space) { result=Release(s->Space); s->Space=nullptr; }
    return result;
}
REIMPL_REPLACE(0x140035b10,leaf::Release_Mode_Selection_PT);
std::uintptr_t Release_Selection_References_PT(void*,void* object) {
    auto* s=static_cast<SelectedObject*>(object); auto* data=s->Selection;
    if(!data) return 0;
    std::uintptr_t result=0;
    if(data->Reference) {
        void* scene=ObjectScene(s); result=reinterpret_cast<std::uintptr_t>(scene);
        if(scene) {
            void* references=leaf::SceneClass_Get_Root_LW(scene); result=reinterpret_cast<std::uintptr_t>(references);
            if(references) {
                references=leaf::SceneClass_Get_Root_LW(scene);
                result=Remove_Reference_NT(references,data->Reference);
            }
        }
        if(data->Reference) { result=Release(data->Reference); data->Reference=nullptr; }
    }
    if(data->Renderable) {
        void* scene=ObjectScene(s); result=reinterpret_cast<std::uintptr_t>(scene);
        if(scene) result=RemoveRenderable(NativeScene(scene),data->Renderable);
        if(data->Renderable) { result=Release(data->Renderable); data->Renderable=nullptr; }
    }
    return result;
}
REIMPL_REPLACE(0x1403c1d80,leaf::Release_Selection_References_PT);
std::uintptr_t Release_Selection_Models_PT(void*,void* object) {
    auto* s=static_cast<SelectedObject*>(object); auto* data=s->Selection;
    if(!data) return 0;
    std::uintptr_t result=0;
    if(data->Model) {
        void* scene=ObjectScene(s); result=reinterpret_cast<std::uintptr_t>(scene);
        if(scene) result=RemoveSceneObject(scene,data->Model);
        if(data->Model) { result=Release(data->Model); data->Model=nullptr; }
    }
    if(data->Line) {
        void* scene=ObjectScene(s); result=reinterpret_cast<std::uintptr_t>(scene);
        if(scene) {
            void* references=leaf::SceneClass_Get_Root_LW(scene); result=reinterpret_cast<std::uintptr_t>(references);
            if(references) {
                references=leaf::SceneClass_Get_Root_LW(scene);
                result=Remove_Reference_NT(references,data->Line);
            }
        }
        if(data->Line) { result=Release(data->Line); data->Line=nullptr; }
    }
    if(data->ModelRenderable) {
        void* scene=ObjectScene(s); result=reinterpret_cast<std::uintptr_t>(scene);
        if(scene) result=RemoveRenderable(NativeScene(scene),data->ModelRenderable);
        if(data->ModelRenderable) { result=Release(data->ModelRenderable); data->ModelRenderable=nullptr; }
    }
    return result;
}
REIMPL_REPLACE(0x1403c1e60,leaf::Release_Selection_Models_PT);
} // namespace leaf
