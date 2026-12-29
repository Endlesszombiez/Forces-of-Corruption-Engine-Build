#include "game/modes/threat_query.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/ui/preview_lists.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/ui/named_metadata.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/frame_completion.hpp"
#include "game/render/application_state.hpp"
#include "game/render/window_platform.hpp"
#include "game/render/display_enumeration.hpp"
#include "game/render/window_collection.hpp"
#include "game/render/window_state.hpp"
#include "game/render/render_thread.hpp"
#include "game/render/device_state.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ru/leaf_api_ru.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_rs/leaf_api_rs.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_rr/leaf_api_rr.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_ni/leaf_api_ni.hpp"
#include "game/leaf/leaf_nj/leaf_api_nj.hpp"
#include "game/leaf/leaf_nv/leaf_api_nv.hpp"
#include <windows.h>
#include "game/render/device.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <intrin.h>
namespace {
// Layout evidenced by the assigned routines; original type name unknown.
struct Position {
    std::uint8_t Pad_0[0x78];
    float X;
    float Y;
    float Z;
    std::uint8_t Pad_84[0x17c];
    void* Attachment;
};
static_assert(offsetof(Position, X) == 0x78);
static_assert(offsetof(Position, Y) == 0x7c);
static_assert(offsetof(Position, Z) == 0x80);
static_assert(offsetof(Position, Attachment) == 0x200);
// Layout evidenced by the assigned routines; original type name unknown.
struct Pulse {
    void* Component;
    Position* Target;
    float Remaining;
    float Intensity;
    std::int32_t Rising;
    std::uint8_t Pad_1c[0x4];
    std::uint8_t Permanent;
    std::uint8_t Tail[0x7];
};
static_assert(offsetof(Pulse, Component) == 0x0);
static_assert(offsetof(Pulse, Target) == 0x8);
static_assert(offsetof(Pulse, Remaining) == 0x10);
static_assert(offsetof(Pulse, Intensity) == 0x14);
static_assert(offsetof(Pulse, Rising) == 0x18);
static_assert(offsetof(Pulse, Permanent) == 0x20);
static_assert(sizeof(Pulse) == 0x28);
// Layout evidenced by the assigned routines; original type name unknown.
struct PulseOwner {
    std::uint8_t Pad_0[0x2230];
    Pulse* Records;
    std::int32_t Count;
    std::uint32_t Capacity;
    std::uint8_t Pad_2240[0x38];
    void* DelayedModel;
    std::uint8_t Delayed;
    std::uint8_t Pad_2281[0x3];
    float Delay;
};
static_assert(offsetof(PulseOwner, Records) == 0x2230);
static_assert(offsetof(PulseOwner, Count) == 0x2238);
static_assert(offsetof(PulseOwner, Capacity) == 0x223c);
static_assert(offsetof(PulseOwner, DelayedModel) == 0x2278);
static_assert(offsetof(PulseOwner, Delayed) == 0x2280);
static_assert(offsetof(PulseOwner, Delay) == 0x2284);
// Layout evidenced by the assigned routines; original type name unknown.
struct PulseMaterial {
    std::uint8_t Pad_0[0x30];
    float Scale;
    std::uint8_t Pad_34[0x4];
    std::uint8_t Alpha;
};
static_assert(offsetof(PulseMaterial, Scale) == 0x30);
static_assert(offsetof(PulseMaterial, Alpha) == 0x38);
// Layout evidenced by the assigned routines; original type name unknown.
struct TimedModel {
    void* Model;
    float Remaining;
    std::uint8_t Permanent;
    std::uint8_t Pad_d[0x3];
    Position* Target;
    std::uint8_t Tail[0x8];
};
static_assert(offsetof(TimedModel, Model) == 0x0);
static_assert(offsetof(TimedModel, Remaining) == 0x8);
static_assert(offsetof(TimedModel, Permanent) == 0xc);
static_assert(offsetof(TimedModel, Target) == 0x10);
static_assert(sizeof(TimedModel) == 0x20);
// Layout evidenced by the assigned routines; original type name unknown.
struct Attachment {
    std::uint8_t Pad_0[0x10];
    void** Render;
};
static_assert(offsetof(Attachment, Render) == 0x10);
// Layout evidenced by the assigned routines; original type name unknown.
struct TimedOwner {
    void* Viewport;
    std::int32_t Mode;
    std::uint8_t Pad_c[0x68];
    float Left;
    float Top;
    float Right;
    float Bottom;
    std::uint8_t Pad_84[0x60];
    float AltLeft;
    float AltTop;
    float AltRight;
    float AltBottom;
    std::uint8_t Pad_f4[0x44];
    void* Scene;
    std::uint8_t Pad_140[0x380];
    TimedModel** First;
    TimedModel** Last;
    std::uint8_t Pad_4d0[0x48];
    float Elapsed;
};
static_assert(offsetof(TimedOwner, Viewport) == 0x0);
static_assert(offsetof(TimedOwner, Mode) == 0x8);
static_assert(offsetof(TimedOwner, Left) == 0x74);
static_assert(offsetof(TimedOwner, Top) == 0x78);
static_assert(offsetof(TimedOwner, Right) == 0x7c);
static_assert(offsetof(TimedOwner, Bottom) == 0x80);
static_assert(offsetof(TimedOwner, AltLeft) == 0xe4);
static_assert(offsetof(TimedOwner, AltTop) == 0xe8);
static_assert(offsetof(TimedOwner, AltRight) == 0xec);
static_assert(offsetof(TimedOwner, AltBottom) == 0xf0);
static_assert(offsetof(TimedOwner, Scene) == 0x138);
static_assert(offsetof(TimedOwner, First) == 0x4c0);
static_assert(offsetof(TimedOwner, Last) == 0x4c8);
static_assert(offsetof(TimedOwner, Elapsed) == 0x518);
// Layout evidenced by the assigned routines; original type name unknown.
struct Tracked {
    std::uint8_t Pad_0[0x8];
    void* Render;
    void* Model;
    std::int32_t Bone;
    std::uint8_t Pad_1c[0x1];
    std::uint8_t Disabled;
    std::uint8_t Pad_1e[0x1];
    std::uint8_t NoTransform;
};
static_assert(offsetof(Tracked, Render) == 0x8);
static_assert(offsetof(Tracked, Model) == 0x10);
static_assert(offsetof(Tracked, Bone) == 0x18);
static_assert(offsetof(Tracked, Disabled) == 0x1d);
static_assert(offsetof(Tracked, NoTransform) == 0x1f);
// Layout evidenced by the assigned routines; original type name unknown.
struct Node {
    Node* Next;
    Node* Previous;
    Tracked* Value;
};
static_assert(offsetof(Node, Next) == 0x0);
static_assert(offsetof(Node, Previous) == 0x8);
static_assert(offsetof(Node, Value) == 0x10);
// Layout evidenced by the assigned routines; original type name unknown.
struct Grid {
    std::uint8_t Pad_0[0xa0];
    float OriginX;
    float OriginY;
    std::uint8_t Pad_a8[0x8];
    std::int32_t Width;
    std::int32_t Height;
    float CellX;
    float CellY;
    std::uint8_t Pad_c0[0x8];
    std::uint64_t Mask;
};
static_assert(offsetof(Grid, OriginX) == 0xa0);
static_assert(offsetof(Grid, OriginY) == 0xa4);
static_assert(offsetof(Grid, Width) == 0xb0);
static_assert(offsetof(Grid, Height) == 0xb4);
static_assert(offsetof(Grid, CellX) == 0xb8);
static_assert(offsetof(Grid, CellY) == 0xbc);
static_assert(offsetof(Grid, Mask) == 0xc8);
// Layout evidenced by the assigned routines; original type name unknown.
struct CellNode {
    CellNode* Next;
    std::uint8_t Pad_8[0x8];
    std::uint32_t Packed;
};
static_assert(offsetof(CellNode, Next) == 0x0);
static_assert(offsetof(CellNode, Packed) == 0x10);
// Layout evidenced by the assigned routines; original type name unknown.
struct CellList {
    std::uint8_t Pad_0[0x8];
    CellNode* Head;
};
static_assert(offsetof(CellList, Head) == 0x8);
// Layout evidenced by the assigned routines; original type name unknown.
struct ModelSlot {
    std::uint8_t Pad_0[0xc8];
    void* Model;
};
static_assert(offsetof(ModelSlot, Model) == 0xc8);
// Layout evidenced by the assigned routines; original type name unknown.
struct SlotRecord {
    ModelSlot* Object;
    std::uint8_t Tail[0x40];
};
static_assert(offsetof(SlotRecord, Object) == 0x0);
static_assert(sizeof(SlotRecord) == 0x48);
template<class F> F Slot(void* object, std::size_t slot) { return (*static_cast<F**>(object))[slot]; }
float FrameTime() { return static_cast<float>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()) / static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()); }
int Truncate(float x) { return _mm_cvttss_si32(_mm_set_ss(x)); }
float ThreatScale(float sum) {
    void* manager = *engine::modes::Manager_Field<void*,0x38>();
    // signature from call site 0x140654593 / 0x14065445b: rcx receiver, eax mode; slot 28.
    auto mode = Slot<std::uint32_t(*)(void*)>(manager,28)(manager);
    return *engine::config::Game_Constants_Offset<float>(mode == 2 ? 0x10f0 : 0x10f4) * sum;
}
} // namespace
namespace leaf {
bool Lua_Category_Weight_RU(void*,void* table,double* output) {
    *output=0.0;
    std::uint64_t categories=~std::uint64_t{0}, number=0;
    Lookup_Lua_Pointer_Bits_NL(table,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c60>(),&categories);
    Lookup_Lua_Number_Bits_NL(table,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c64>(),&number);
    double factor; std::memcpy(&factor,&number,8);
    if (void* manager=*engine::modes::Tactical_Perception_Grid_Field<void*>()) *output=static_cast<double>(Sum_Category_Weights_RS(manager,categories,nullptr,1,static_cast<float>(factor)));
    return true;
}
REIMPL_REPLACE(0x140737ee0,leaf::Lua_Category_Weight_RU);
// The tail callee is void; callers 0x1402e4353, 0x14031fadc,
// 0x1403ca6d1 and 0x1403ca8bb ignore rax (rule 7).
void Restart_Slot_Animation_RU(std::int32_t index,std::int32_t group,std::uint32_t animation,std::uint8_t mode) {
    auto* object=static_cast<ModelSlot*>(engine::ui::Named_Binding(index));
    if (!object) return;
    void* model=object->Model;
    // rdx/r8/r9 retain the incoming group/index/mode at 0x140347d3d.
    Set_Model_Animation_State_RO(model,group,animation,mode,0.0f,1.0f,FrameTime(),0);
    Set_Animation_Frame_Integer_ML(model,0,FrameTime());
    Update_Model_Animations_RS(model,FrameTime(),1);
}
REIMPL_REPLACE(0x140347cd0,leaf::Restart_Slot_Animation_RU);
void Update_Tracked_Models_RU(float time) {
    engine::ui::Preview_List(false);engine::ui::Preview_List(true);engine::ui::Preview_Traversal traversal;
    // Original local spans rsp+20..50 (0x30); the callee writes all 48 bytes.
    std::uint32_t matrix[12];
    for (auto address : {std::uintptr_t{0x140b0a2e8},std::uintptr_t{0x140b0a2f8}}) {
        Node* node=(*engine::ui::Preview_Head<Node>(address==0x140b0a2e8))->Next;
        while (node!=*engine::ui::Preview_Head<Node>(address==0x140b0a2e8)) {
            Tracked* item=node->Value;
            if (!item->Disabled && item->Model) {
                Update_Model_Animations_RS(item->Model,time,0);
                const auto bone=item->Bone;
                if (bone>-1 && !item->NoTransform) {
                    void* model=game::Get_Hierarchy_Model(item->Model);
                    alHModel_Copy_Matrix_NF(model,bone,matrix);
                    Copy_Block48_LS_Entry(item->Render,matrix);
                }
            }
            node=node->Next;
        }
    }
}
REIMPL_REPLACE(0x1402718e0,leaf::Update_Tracked_Models_RU);
float Sum_Cell_List_Threats_RU(void* self,void* list,std::uint64_t mask,void* player,std::uint8_t relation,float adjustment,void* excluded,void* faction) {
    auto* grid=static_cast<Grid*>(self); auto* cells=static_cast<CellList*>(list);
    if (!(grid->Mask & mask)) return 0.0f;
    engine::modes::ThreatQuery query(self,mask,player,relation,adjustment,excluded,faction);
    float sum=0.0f;
    for (CellNode* n=cells->Head->Next;n!=cells->Head;n=n->Next) {
        const auto packed=n->Packed;
        sum+=query.Score(static_cast<std::int32_t>(packed&0xffff),static_cast<std::int32_t>(packed>>16));
    }
    return ThreatScale(sum);
}
REIMPL_REPLACE(0x1406544a0,leaf::Sum_Cell_List_Threats_RU);
float Sum_Rectangle_Threats_RU(void* self,const float* rect,std::uint64_t mask,void* player,std::uint8_t relation,float adjustment,void* excluded,void* faction) {
    auto* g=static_cast<Grid*>(self);
    if (!(g->Mask&mask)) return 0.0f;
    const int x0=Truncate((rect[0]-g->OriginX)/g->CellX);
    const int xmin=x0>0?x0:0;
    const int x1=Truncate(((rect[0]-g->OriginX)+rect[2])/g->CellX);
    const int xmax=x1<g->Width-1?x1:g->Width-1;
    const int y0=Truncate((g->OriginY-(rect[3]+rect[1]))/g->CellY);
    const int ymin=y0>0?y0:0;
    const int y1=Truncate((g->OriginY-rect[1])/g->CellY);
    const int ymax=y1<g->Height-1?y1:g->Height-1;
    engine::modes::ThreatQuery query(self,mask,player,relation,adjustment,excluded,faction);
    float sum=0.0f;
    for(int y=ymin;y<=ymax;++y) for(int x=xmin;x<=xmax;++x) sum+=query.Score(x,y);
    return ThreatScale(sum);
}
REIMPL_REPLACE(0x140654290,leaf::Sum_Rectangle_Threats_RU);
void Update_Pulse_Components_RU(void* self,float delta) {
    auto* owner=static_cast<PulseOwner*>(self);
    int originalCount=owner->Count;
    for(int i=originalCount-1;i>=0;--i,--originalCount) {
        Pulse* r=owner->Records+i;
        void* component=r->Component;
        const bool permanent=r->Permanent!=0;
        if(!permanent) r->Remaining-=delta;
        if(0.0f>=r->Remaining && !permanent) {
            if(component) { ButtonComponent_Destroy_PS(component); reimpl::call<void>(0x140769c94,component,std::uint64_t{0x600}); }
            if(i<owner->Count) {
                int count=owner->Count-i-1;
                if(count!=0) {
                    if(owner->Capacity&0x80000000u) std::memmove(owner->Records+i,owner->Records+originalCount,static_cast<std::size_t>(count)*40);
                    else if(count>0) {
                        if(i>originalCount) {
                            int source=owner->Count-1,dest=i-1+count;
                            for(int n=0;n<count;++n) owner->Records[dest-n]=owner->Records[source-n];
                        } else for(int n=0;n<count;++n) owner->Records[i+n]=owner->Records[i+n+1];
                    }
                }
                --owner->Count;
            }
        } else {
            // signature from call site 0x140315e72: rcx component; full rax material; slot 76.
            auto* material=static_cast<PulseMaterial*>(Slot<void*(*)(void*)>(component,76)(component));
            const float step=delta*1024.0f;
            if(!r->Rising) {
                float value=r->Intensity-step;
                // MINSS returns its second operand for unordered inputs.
                value=(-255.0f>value)?-255.0f:((255.0f<value)?255.0f:value);
                r->Intensity=value;
                if(0.0f>=value) { r->Rising=1; r->Intensity=-value; }
            } else {
                float value=step+r->Intensity;
                value=(-255.0f>value)?-255.0f:((255.0f<value)?255.0f:value);
                r->Intensity=value;
                if(value>=255.0f) { r->Rising=0;r->Intensity=255.0f-(value-255.0f); }
            }
            material->Alpha=static_cast<std::uint8_t>(Truncate(r->Intensity));
            material->Scale=r->Intensity/512.0f+0.5f;
            if(r->Target) { float position[3]={r->Target->X,r->Target->Y,r->Target->Z}; Position_Credits_Component_RR(self,position,&r->Component); }
        }
    }
    if(owner->Delayed) {
        owner->Delay-=delta;
        if(0.0f>=owner->Delay) {
            void* manager=*engine::modes::Manager_Field<void*,0x38>();
            if(manager) {
                // signature from call site 0x140315ff6: rcx manager; rax receiver; slot 32.
                void* scene=Slot<void*(*)(void*)>(manager,32)(manager);
                // signature from call site 0x140316009: rcx scene, rdx delayed model,
                // r8 freshly loaded scene vtable; slot 6.
                void* sceneTable=*static_cast<void**>(scene);
                Slot<void(*)(void*,void*,void*)>(scene,6)(scene,owner->DelayedModel,sceneTable);
                Set_Flag_Pair(owner->DelayedModel,1);
                leaf_f::Set_Flag_Bit7(static_cast<leaf_f::FlagOwner*>(static_cast<void*>(owner->DelayedModel)),0);
                owner->Delayed=0;
            }
        }
    }
}
REIMPL_REPLACE(0x140315c40,leaf::Update_Pulse_Components_RU);
void Update_Timed_Models_RU(void* self,float delta) {
    auto* owner=static_cast<TimedOwner*>(self);
    if(0.0f>=delta) return;
    owner->Elapsed=delta+owner->Elapsed;
    auto** cursor=owner->First;
    while(cursor!=owner->Last) {
        TimedModel* item=*cursor;
        bool expired=false;
        if(!item->Permanent) { item->Remaining-=delta; expired=0.0f>=item->Remaining; }
        if(expired) {
            void* scene=owner->Scene;
            void* hierarchy=game::Get_Hierarchy_Model(item->Model);
            // signature from call site 0x1403587ba: rcx scene, rdx hierarchy; slot 22.
            Slot<void(*)(void*,void*)>(scene,22)(scene,hierarchy);
            if(item->Model) {
                // signature from call site 0x1403587cb: only rcx defined; slot 1 release.
                Slot<void(*)(void*)>(item->Model,1)(item->Model); item->Model=nullptr;
            }
            item->Target=nullptr;
            foundation::Deallocate_Sized(item,std::uint64_t{0x20});
            std::memmove(cursor,cursor+1,static_cast<std::size_t>(owner->Last-(cursor+1))*8);
            --owner->Last;
        } else {
            auto* target=item->Target;
            if(target) {
                void* attachment=target->Attachment;
                if(!attachment) attachment=reimpl::original<void*(*)(void*)>(0x140390d90)(target);
                if(attachment) {
                    void** render=static_cast<Attachment*>(attachment)->Render;
                    if(render) {
                        float position[2];
                        leaf::Normalize_Viewport_Point_YW(owner->Viewport,position,target->X,target->Y);
                        const bool alternate=owner->Mode==1;
                        const float left=alternate?owner->AltLeft:owner->Left,top=alternate?owner->AltTop:owner->Top;
                        const float right=alternate?owner->AltRight:owner->Right,bottom=alternate?owner->AltBottom:owner->Bottom;
                        const float x=position[0]*std::fabs(right-left)*0.5f+(left+right)*0.5f;
                        const float y=position[1]*std::fabs(bottom-top)*0.5f+(top+bottom)*0.5f;
                        // signature from call site 0x14035894e: rcx render object, rax matrix; slot 7.
                        const float* source=Slot<const float*(*)(void*)>(*render,7)(*render);
                        float matrix[12];
                        for(int row=0;row<3;++row) for(int col=0;col<3;++col) matrix[row*4+col]=source[row*4+col];
                        matrix[3]=x;matrix[7]=y;matrix[11]=(-10.0f);
                        // signature from call site 0x1403589ea: rcx render, rdx 0x30-byte matrix; slot 5.
                        Slot<void(*)(void*,const float*)>(*render,5)(*render,matrix);
                    }
                }
            }
            Update_Model_Animations_RS(item->Model,FrameTime(),0);
            ++cursor;
        }
    }
}
REIMPL_REPLACE(0x140358700,leaf::Update_Timed_Models_RU);

} // namespace leaf
