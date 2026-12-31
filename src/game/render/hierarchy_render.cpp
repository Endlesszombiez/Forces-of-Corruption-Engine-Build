#include "game/render/draw_profile.hpp"
#include "hierarchy_model.hpp"
#include "game/application/development_session.hpp"
#include "mesh_batch.hpp"
#include "renderable_mesh.hpp"
#include "tick_attachments.hpp"
#include "material_frame.hpp"
#include "tick_transforms.hpp"
#include "sky_links.hpp"
#include "game/anim/pose_session.hpp"
#include "task_context.hpp"
#include "render_features.hpp"
#include "render_state.hpp"
#include "irradiance.hpp"
#include "game/anim/animation_math.hpp"
#include "game/anim/skeleton_orientation.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "core/hook.hpp"
#include <cstring>
#include <cmath>
#include <stdexcept>
namespace engine::graphics {
namespace {
struct Vector3_ACQ { float X, Y, Z; };
struct Matrix_ACQ { float Values[12]; };
static_assert(sizeof(Vector3_ACQ) == 12);
static_assert(offsetof(Vector3_ACQ, X) == 0);
static_assert(offsetof(Vector3_ACQ, Y) == 4);
static_assert(offsetof(Vector3_ACQ, Z) == 8);
static_assert(sizeof(Matrix_ACQ) == 0x30);
static_assert(offsetof(Matrix_ACQ, Values) == 0);
struct Skeleton_Resource_ACQ {
    std::uint8_t Pad00[0x10];
    std::int32_t BillboardCount;
    std::uint8_t Pad14[0x1c];
    std::int16_t* Parent;
    std::uint8_t Pad38[0x10];
    float* BillboardOffset;
};
static_assert(offsetof(Skeleton_Resource_ACQ, BillboardCount) == 0x10);
static_assert(offsetof(Skeleton_Resource_ACQ, Parent) == 0x30);
static_assert(offsetof(Skeleton_Resource_ACQ, BillboardOffset) == 0x48);
struct Skeleton_ACQ {
    Skeleton_Resource_ACQ* Resource;
    std::int32_t Count;
    std::uint8_t Pad0c[4];
    std::uint8_t* Flags;
    std::uint8_t Pad18[0x10];
    Matrix_ACQ* Transforms;
};
static_assert(offsetof(Skeleton_ACQ, Resource) == 0);
static_assert(offsetof(Skeleton_ACQ, Count) == 8);
static_assert(offsetof(Skeleton_ACQ, Flags) == 0x10);
static_assert(offsetof(Skeleton_ACQ, Transforms) == 0x28);
struct View_ACQ {
    Matrix_ACQ Transform;
    std::uint8_t Pad30[0x2d4];
    std::uint8_t DisableBillboards;
};
static_assert(offsetof(View_ACQ, Transform) == 0);
static_assert(offsetof(View_ACQ, DisableBillboards) == 0x304);
struct View_Directions_ACQ {
    std::uint8_t Pad00[0x1ac];
    Vector3_ACQ Direction;
    std::uint8_t Pad1b8[0x20];
    Vector3_ACQ Up;
};
static_assert(offsetof(View_Directions_ACQ, Direction) == 0x1ac);
static_assert(offsetof(View_Directions_ACQ, Up) == 0x1d8);
struct Bone_Binding_ACQ {
    std::int32_t Index;
    std::uint32_t Pad04;
    void* Object;
};
static_assert(sizeof(Bone_Binding_ACQ) == 0x10);
static_assert(offsetof(Bone_Binding_ACQ, Index) == 0);
static_assert(offsetof(Bone_Binding_ACQ, Object) == 8);
struct Modifier_Link_ACQ {
    void* Unknown00;
    Modifier_Link_ACQ* Next;
    void* Unknown10;
    void* Member;
};
static_assert(offsetof(Modifier_Link_ACQ, Next) == 8);
static_assert(offsetof(Modifier_Link_ACQ, Member) == 0x18);
struct Model_Flags_ACQ {
    std::uint8_t Pad00[0x30];
    std::uint8_t Flags;
};
static_assert(offsetof(Model_Flags_ACQ, Flags) == 0x30);
struct Hierarchy_Model_ACQ {
    void** Vtable;
    std::uint8_t Pad08[0x28];
    std::uint8_t Flags;
    std::uint8_t FlagsHigh;
    std::uint8_t Pad32[0x12];
    float PositionX;
    std::uint8_t Pad48[0xc];
    float PositionY;
    std::uint8_t Pad58[0xc];
    float PositionZ;
    std::uint8_t Pad68[0x48];
    Model_Flags_ACQ* Metadata;
    std::uint8_t PadB8[0x30];
    Skeleton_ACQ* Skeleton;
    Bone_Binding_ACQ* BindingsFirst;
    Bone_Binding_ACQ* BindingsLast;
    std::uint8_t Pad100[0x3c];
    float Color[4];
    std::uint8_t Pad14c[4];
    void (*BeforeRender)(void*, void*, std::uintptr_t, std::uintptr_t);
    std::uint8_t Pad158[0x44];
    float ScreenCoverage;
    std::uint8_t Pad1a0[0x18];
    Modifier_Link_ACQ Modifiers;
};
static_assert(offsetof(Hierarchy_Model_ACQ, Vtable) == 0);
static_assert(offsetof(Hierarchy_Model_ACQ, Flags) == 0x30);
static_assert(offsetof(Hierarchy_Model_ACQ, FlagsHigh) == 0x31);
static_assert(offsetof(Hierarchy_Model_ACQ, PositionX) == 0x44);
static_assert(offsetof(Hierarchy_Model_ACQ, PositionY) == 0x54);
static_assert(offsetof(Hierarchy_Model_ACQ, PositionZ) == 0x64);
static_assert(offsetof(Hierarchy_Model_ACQ, Metadata) == 0xb0);
static_assert(offsetof(Hierarchy_Model_ACQ, Skeleton) == 0xe8);
static_assert(offsetof(Hierarchy_Model_ACQ, BindingsFirst) == 0xf0);
static_assert(offsetof(Hierarchy_Model_ACQ, BindingsLast) == 0xf8);
static_assert(offsetof(Hierarchy_Model_ACQ, Color) == 0x13c);
static_assert(offsetof(Hierarchy_Model_ACQ, BeforeRender) == 0x150);
static_assert(offsetof(Hierarchy_Model_ACQ, ScreenCoverage) == 0x19c);
static_assert(offsetof(Hierarchy_Model_ACQ, Modifiers) == 0x1b8);
struct Context_View_ACQ { View_ACQ* View; View_Directions_ACQ* Directions; };
static_assert(offsetof(Context_View_ACQ, View) == 0);
static_assert(offsetof(Context_View_ACQ, Directions) == 8);
struct Bounds_ACQ { Vector3_ACQ Center, Extent; };
static_assert(sizeof(Bounds_ACQ) == 0x18);
static_assert(offsetof(Bounds_ACQ, Center) == 0);
static_assert(offsetof(Bounds_ACQ, Extent) == 12);
struct Splash_Owner_ACQ { std::uint8_t Pad00[0x28]; void* State; };
static_assert(offsetof(Splash_Owner_ACQ, State) == 0x28);

template<class Fn> Fn Virtual_ACQ(void* object, std::size_t slot) {
    return (*static_cast<Fn**>(object))[slot];
}

struct Render_Context_ACQ {
    Context_View_ACQ Cameras;
    std::uint32_t ActiveCount, Flags;
    std::uint8_t Pad18[4];
    std::int32_t Mode;
    std::uint8_t Pad20[0x10];
    Skeleton_ACQ* SkeletonStack[16];
    std::int32_t SkeletonDepth;
    std::uint8_t PadB4[0x114];
    void* ModifierStack[16];
    std::int32_t ModifierCount;
};
static_assert(offsetof(Render_Context_ACQ, Cameras) == 0);
static_assert(offsetof(Render_Context_ACQ, ActiveCount) == 0x10);
static_assert(offsetof(Render_Context_ACQ, Flags) == 0x14);
static_assert(offsetof(Render_Context_ACQ, Mode) == 0x1c);
static_assert(offsetof(Render_Context_ACQ, SkeletonStack) == 0x30);
static_assert(offsetof(Render_Context_ACQ, SkeletonDepth) == 0xb0);
static_assert(offsetof(Render_Context_ACQ, ModifierStack) == 0x1c8);
static_assert(offsetof(Render_Context_ACQ, ModifierCount) == 0x248);
struct Context_Colors_ACQ {
    std::uint8_t Pad00[0xa4];
    float Colors[18][4];
    std::int32_t Depth;
};
static_assert(offsetof(Context_Colors_ACQ, Colors) == 0xa4);
static_assert(offsetof(Context_Colors_ACQ, Depth) == 0x1c4);
struct Context_Lighting_ACQ {
    std::uint8_t Pad00[0x248];
    float* Stack[17];
    std::int32_t Depth;
    float Coefficients[4096][27];
    std::int32_t Count;
    float SpecialBounds[4];
};
static_assert(offsetof(Context_Lighting_ACQ, Stack) == 0x248);
static_assert(offsetof(Context_Lighting_ACQ, Depth) == 0x2d0);
static_assert(offsetof(Context_Lighting_ACQ, Coefficients) == 0x2d4);
static_assert(offsetof(Context_Lighting_ACQ, Count) == 0x6c2d4);
static_assert(offsetof(Context_Lighting_ACQ, SpecialBounds) == 0x6c2d8);
struct Type_Info_ACQ { void* Unknown00; Type_Info_ACQ* Parent; };
static_assert(offsetof(Type_Info_ACQ, Parent) == 8);

struct Light_XS {
    void* Vtable;std::uint8_t Pad08[0x28];std::uint8_t Flags,Flags31;std::uint8_t Gap32[0xb6];
    std::uint8_t Enabled;std::uint8_t GapE9[3];std::int32_t Mode;float Color[3];float Intensity;
    float OuterRadius,InnerRadius;std::uint8_t Gap108[8];float ConeCos,ConeScale,Fade,FadeDuration;
};
static_assert(offsetof(Light_XS,Flags)==0x30);
static_assert(offsetof(Light_XS,Flags31)==0x31);
static_assert(offsetof(Light_XS,Enabled)==0xe8);
static_assert(offsetof(Light_XS,Mode)==0xec);
static_assert(offsetof(Light_XS,Color)==0xf0);
static_assert(offsetof(Light_XS,Intensity)==0xfc);
static_assert(offsetof(Light_XS,OuterRadius)==0x100);
static_assert(offsetof(Light_XS,InnerRadius)==0x104);
static_assert(offsetof(Light_XS,ConeCos)==0x110);
static_assert(offsetof(Light_XS,ConeScale)==0x114);
static_assert(offsetof(Light_XS,Fade)==0x118);
static_assert(offsetof(Light_XS,FadeDuration)==0x11c);
struct Light_Transform_XS { float Rows[3][4]; };
bool Disabled(void* p){auto* r=static_cast<Renderable*>(p);if(r->Parent)r->Parent->Update_Parent();return (r->Flags[0]&2)!=0;}
void Set_Context_Flags(void* p,std::uint32_t f){auto& c=*static_cast<Render_Task_Context*>(p);c.Mask=f;if(!Render_Features().Distortion||!c.Defaults.Storage[0])c.Mask&=~0x800u;}
void Accumulate_Hierarchy_Light(void* object,const float* position,float* coefficients){
    auto* self=static_cast<Light_XS*>(object);
    if(Disabled(self)||(self->Flags&0xd)||!self->Enabled)return;
    if(self->Mode<0||self->Mode>2)throw std::invalid_argument("Invalid hierarchy light mode");
    Vector3_ACQ color{self->Intensity*self->Color[0],self->Intensity*self->Color[1],self->Intensity*self->Color[2]};
    if(self->FadeDuration>0.0f){float fade=self->Fade/self->FadeDuration;if(!(fade>=0.0f))fade=0;else if(!(fade<1.0f))fade=1;color.X*=fade;color.Y*=fade;color.Z*=fade;}
    // Signature from call site 0x14014aff2: rcx light; rax transform pointer.
    auto* transform=static_cast<Light_Transform_XS*>((*static_cast<void*(***)(void*)>(object))[12](object));
    const float x=transform->Rows[0][3]-position[0],y=transform->Rows[1][3]-position[1],z=transform->Rows[2][3]-position[2];
    const float distanceZ=self->Flags31&0x10?0.0f:z;
    const float distance=std::sqrt((x*x+y*y)+distanceZ*distanceZ);
    if(distance>self->OuterRadius)return;
    float attenuation=(self->OuterRadius-distance)/(self->OuterRadius-self->InnerRadius);
    if(!(attenuation<1.0f))attenuation=1.0f; // MINSS selects the second operand for NaN.
    color.X*=attenuation;color.Y*=attenuation;color.Z*=attenuation;
    Vector3_ACQ direction;
    if(self->Mode==0){const float reciprocal=1.0f/distance;direction={reciprocal*x,reciprocal*y,reciprocal*distanceZ};}
    else if(self->Mode==1)direction={transform->Rows[0][2],transform->Rows[1][2],transform->Rows[2][2]};
    else if(self->Mode==2){
        direction={transform->Rows[0][2],transform->Rows[1][2],transform->Rows[2][2]};
        normalize_constraint_vector(&direction.X);Vector3_ACQ delta{x,y,z};normalize_constraint_vector(&delta.X);
        float cone=(((delta.Y*direction.Y+delta.X*direction.X)+delta.Z*direction.Z)-self->ConeCos)*self->ConeScale;
        if(!(cone>=0.0f))cone=0;else if(!(cone<1.0f))cone=1;
        color.X*=cone;color.Y*=cone;color.Z*=cone;
    }
    Accumulate_SH_Irradiance(coefficients,&direction.X,&color.X,1.0f);
}
}
std::uint32_t Orient_Hierarchy_Bone(void* self, std::int32_t index, void* context) {
    auto* skeleton = static_cast<Skeleton_ACQ*>(self);
    auto* render = static_cast<Context_View_ACQ*>(context);
    View_ACQ* view = render->View;
    auto* directions = render->Directions;
    const std::uint8_t flags = skeleton->Flags[index];
    if (!(flags & 0x78) || view->DisableBillboards) return 0;
    const std::int16_t parent = skeleton->Resource->Parent[index];
    auto* matrix = &skeleton->Transforms[index];
    float a[4], b[4]; // Original locals are 0x10 bytes apart.
    switch ((flags >> 3) & 15) { // Jump table at 0x14014773c, seven RVAs checked.
    case 1:
        b[0] = view->Transform.Values[1]; b[1] = view->Transform.Values[5]; b[2] = view->Transform.Values[9];
        a[0] = view->Transform.Values[2]; a[1] = view->Transform.Values[6]; a[2] = view->Transform.Values[10];
        orient_resource_basis(matrix->Values, a, b);
        break;
    case 2:
        orient_resource_toward_view(matrix->Values, view->Transform.Values);
        break;
    case 3:
        b[0] = view->Transform.Values[2]; b[1] = view->Transform.Values[6]; b[2] = view->Transform.Values[10];
        align_resource_basis(matrix->Values, b);
        break;
    case 4:
        align_resource_basis(matrix->Values, &directions->Up.X);
        break;
    case 5:
        b[0] = directions->Direction.X; b[1] = directions->Direction.Y; b[2] = directions->Direction.Z;
        align_resource_basis(matrix->Values, b);
        break;
    case 6: {
        const float x = skeleton->Transforms[parent].Values[3];
        const float y = skeleton->Transforms[parent].Values[7];
        const float z = skeleton->Transforms[parent].Values[11];
        matrix->Values[3] = x; matrix->Values[7] = y; matrix->Values[11] = z;
        orient_resource_toward_view(matrix->Values, view->Transform.Values);
        std::memcpy(a,engine::graphics::Lighting_Field<float,0x140a700e8>(),12); // rule 9: forward don't-cares
        normalize_constraint_vector(a);
        matrix = &skeleton->Transforms[index];
        b[0] = matrix->Values[1]; b[2] = matrix->Values[9]; b[1] = matrix->Values[5];
        const float length = normalize_constraint_vector(b);
        const float dot = (a[0] * b[0] + a[1] * b[1]) + a[2] * b[2];
        const float dz = a[2] - b[2] * dot;
        const float dx = a[0] - b[0] * dot;
        const float dy = a[1] - b[1] * dot;
        const float scale = length * skeleton->Resource->BillboardOffset[index];
        matrix->Values[11] = scale * dz + z;
        matrix->Values[3] = scale * dx + x;
        matrix->Values[7] = scale * dy + y;
        break;
    }
    case 7: {
        const float x = view->Transform.Values[3], y = view->Transform.Values[7], z = view->Transform.Values[11];
        std::memcpy(b,engine::graphics::Lighting_Field<float,0x140a70148>(),12);
        const float scale = skeleton->Resource->BillboardOffset[index];
        matrix = &skeleton->Transforms[index];
        matrix->Values[3] = b[0] * scale + x;
        matrix->Values[7] = b[1] * scale + y;
        matrix->Values[11] = b[2] * scale + z;
        orient_resource_toward_view(matrix->Values, view->Transform.Values);
        break;
    }
    default: break;
    }
    return 1;
}
void Update_Hierarchy_Billboards(void* self, void* context) {
    // rule 15: all returns leave only loop/call temporaries in rax.
    auto* model = static_cast<Hierarchy_Model_ACQ*>(self);
    auto* skeleton = model->Skeleton;
    if (skeleton->Resource->BillboardCount <= 0) return;
    std::int32_t changed = 0;
    for (std::int32_t i = 0; i < skeleton->Count; ++i) {
        if ((skeleton->Flags[i] & 0x78) && Orient_Hierarchy_Bone(skeleton, i, context)) ++changed;
    }
    if (changed <= 0) return;
    for (std::uint32_t i = 0; i < static_cast<std::uint64_t>(model->BindingsLast - model->BindingsFirst); ++i) {
        auto* bindings = model->BindingsFirst;
        skeleton = model->Skeleton;
        const std::int64_t index = bindings[i].Index;
        void* object = bindings[i].Object;
        if (skeleton->Flags[index] & 0x78) {
            // signature from call site 0x14012e99d: rcx receiver, rdx matrix,
            // r8 current binding array, r9 sign-extended bone index; return ignored.
            Virtual_ACQ<void (*)(void*, Matrix_ACQ*, Bone_Binding_ACQ*, std::int64_t)>(object, 11)(object, &skeleton->Transforms[index], bindings, index);
        }
    }
}
void Queue_Hierarchy(void* self, void* context, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    // alHModel vtable 0x140818d90, slot 8. rule 15: all rax values are
    // callback, arithmetic or loop temporaries; there is no deliberate return.
    if(!self||!context)throw std::invalid_argument("Null hierarchy render input");
    auto* model = static_cast<Hierarchy_Model_ACQ*>(self);
    auto* render = static_cast<Render_Context_ACQ*>(context);
    auto* colors = static_cast<Context_Colors_ACQ*>(context);
    auto* lighting = static_cast<Context_Lighting_ACQ*>(context);
    if(colors->Depth<0||colors->Depth>=16||render->SkeletonDepth<0||render->SkeletonDepth>=16||render->ModifierCount<0||render->ModifierCount>16||lighting->Depth<0||lighting->Depth>=16)throw std::out_of_range("Hierarchy render stack");
    struct Restore {
     Render_Context_ACQ* R;Context_Colors_ACQ* C;Context_Lighting_ACQ* L;
     int Skeleton,Modifiers,Colors,Light;std::uint32_t Flags;float* Next;bool Complete=false;
     ~Restore(){R->SkeletonDepth=Skeleton;R->ModifierCount=Modifiers;C->Depth=Colors;L->Depth=Light;L->Stack[Light+1]=Next;if(!Complete)R->Flags=Flags;}
    } restore{render,colors,lighting,render->SkeletonDepth,render->ModifierCount,colors->Depth,lighting->Depth,render->Flags,lighting->Stack[lighting->Depth+1]};
    if(!model->Skeleton)throw std::invalid_argument("Missing hierarchy render skeleton");
    if (model->BeforeRender) {
        // signature from call site 0x14012be78: rcx context, rdx model,
        // entry r8/r9 untouched and forwarded; no floating value is defined.
        model->BeforeRender(context, self, pass_r8, pass_r9);
    }
    if (Disabled(self) || (model->Flags & 0xd)) return;
    if (!Hierarchy_Options().LOD_Enabled) model->ScreenCoverage = 1.f;
    else if (render->Cameras.View) {
        auto* view = render->Cameras.View;
        Bounds_ACQ bounds;
        leaf::Update_Renderable_Bounds_OW(self, &bounds);
        model->ScreenCoverage=Choose_Coverage(false,view,bounds.Center.X,bounds.Center.Y,bounds.Center.Z,
            bounds.Extent.X,bounds.Extent.Y,bounds.Extent.Z,10.995574f,[&] {
            float input[4], center[4], right[4], up[4], forward[4];
            input[0] = bounds.Center.X; input[1] = bounds.Center.Y; input[2] = bounds.Center.Z;
            leaf::Project_Position_CB(view, input, center);
            input[0] = bounds.Extent.X + bounds.Center.X; input[1] = bounds.Center.Y; input[2] = bounds.Center.Z;
            leaf::Project_Position_CB(view, input, right);
            input[0] = bounds.Center.X; input[1] = bounds.Extent.Y + bounds.Center.Y; input[2] = bounds.Center.Z;
            leaf::Project_Position_CB(view, input, up);
            input[0] = bounds.Center.X; input[1] = bounds.Center.Y; input[2] = bounds.Extent.Z + bounds.Center.Z;
            leaf::Project_Position_CB(view, input, forward);
            const float fy = center[1] - forward[1];
            const float fx = center[0] - forward[0];
            const float ux = center[0] - up[0];
            const float rx = center[0] - right[0];
            const float uy = center[1] - up[1];
            const float ry = center[1] - right[1];
            float coverage = ux * ux + uy * uy;
            const float forward_area = fx * fx + fy * fy;
            const float right_area = rx * rx + ry * ry;
            // MAXSS chooses the second operand for equal/unordered inputs.
            coverage = coverage > forward_area ? coverage : forward_area;
            coverage = coverage > right_area ? coverage : right_area;
            coverage *= 10.995574f; // checked 10.995574f
            if (!(coverage >= 0.0f)) coverage = 0.0f;
            else {
                const float one = (1.0f);
                coverage = coverage < one ? coverage : one;
            }
            return coverage;
        });
    }
    Update_Hierarchy_Visibility(self, 0);
    std::int32_t depth = colors->Depth;
    colors->Colors[depth + 1][0] = colors->Colors[depth][0];
    colors->Colors[depth + 1][1] = colors->Colors[depth][1];
    colors->Colors[depth + 1][2] = colors->Colors[depth][2];
    colors->Colors[depth + 1][3] = colors->Colors[depth][3];
    depth = colors->Depth;
    colors->Colors[depth + 1][0] = colors->Colors[depth + 1][0] * model->Color[0];
    colors->Colors[depth + 1][1] = model->Color[1] * colors->Colors[depth + 1][1];
    colors->Colors[depth + 1][2] = model->Color[2] * colors->Colors[depth + 1][2];
    colors->Colors[depth + 1][3] = model->Color[3] * colors->Colors[depth + 1][3];
    depth = colors->Depth;
    colors->Depth = depth + 1;
    // COMISS 0,alpha; JB enters for positive alpha AND unordered (NaN).
    if (0.0f >= colors->Colors[depth + 1][3]) { colors->Depth = depth; return; }
    Bounds_ACQ bounds;
    render->ActiveCount = 0;
    leaf::Update_Renderable_Bounds_OW(self, &bounds);
    // signature from call site 0x14012c177: rcx model only, slot 15;
    // other volatile registers were consumed by leaf::Update_Renderable_Bounds_OW.
    Virtual_ACQ<void (*)(void*)>(self, 15)(self);
    Skeleton_ACQ* skeleton = model->Skeleton;
    if (skeleton->Resource->BillboardCount > 0) {
        std::int32_t changed = 0;
        if (skeleton->Count > 0) {
            for (std::int32_t i = 0; i < skeleton->Count; ++i) {
                if ((skeleton->Flags[i] & 0x78) && Orient_Hierarchy_Bone(skeleton, i, context)) ++changed;
            }
            skeleton = model->Skeleton;
        }
        if (changed > 0) {
            for (std::uint32_t i = 0; i < static_cast<std::uint64_t>(model->BindingsLast - model->BindingsFirst); ++i) {
                skeleton = model->Skeleton;
                auto* bindings = model->BindingsFirst;
                const std::int64_t index = bindings[i].Index;
                void* object = bindings[i].Object;
                if (skeleton->Flags[index] & 0x78) {
                    // signature from call site 0x14012c22d: rcx receiver,
                    // rdx transform, r8 binding array, r9 bone index.
                    Virtual_ACQ<void (*)(void*, Matrix_ACQ*, Bone_Binding_ACQ*, std::int64_t)>(object, 11)(object, &skeleton->Transforms[index], bindings, index);
                    skeleton = model->Skeleton;
                }
            }
        }
    }
    render->SkeletonStack[render->SkeletonDepth] = skeleton;
    ++render->SkeletonDepth;
    std::int32_t pushed_modifiers = 0;
    Modifier_Link_ACQ* link = model->Modifiers.Next;
    if (render->Mode == 1) {
        while (link != &model->Modifiers) {
            void* modifier = link->Member ? static_cast<void*>(static_cast<std::uint8_t*>(link->Member) - 0x10) : nullptr;
            // signature from call site 0x14012c2ab: rcx modifier, rdx
            // context, r8 model. Slot 4 returns a byte predicate.
            if (Virtual_ACQ<bool (*)(void*, void*, void*)>(modifier, 4)(modifier, context, self)) {
                if(render->ModifierCount>=16)throw std::out_of_range("Hierarchy modifier stack");
                render->ModifierStack[render->ModifierCount] = modifier;
                ++render->ModifierCount;
                ++pushed_modifiers;
            }
            link = link->Next;
        }
    }
    if (model->Metadata && (model->Metadata->Flags & 0x40)) {
        const float radius = bounds.Extent.Z;
        const float z = bounds.Center.Z - radius;
        const float diameter = radius * 2.f; // checked 2.0f
        lighting->SpecialBounds[0] = bounds.Center.X;
        lighting->SpecialBounds[2] = z;
        lighting->SpecialBounds[3] = diameter;
        lighting->SpecialBounds[1] = bounds.Center.Y;
    }
    const auto saved_flags = render->Flags;
    if (!(model->FlagsHigh & 1)) Set_Context_Flags(context, saved_flags & ~std::uint32_t{0x40});
    static const auto collect=[] {
        if (!development::Background()) return 0;
        const auto setting=development::Environment("EAW_FORK_COLLECT");
        return setting=="1" ? 1 : setting=="verify" ? 2 : 0;
    }();
    const auto* mesh_table=mesh_batch::Arena::Active(context) && tick_attachments::Known(self)
        ? collision_children::mesh_table.load(std::memory_order_relaxed) : nullptr;
    float* coefficients = nullptr;
    if (Hierarchy_Options().Local_Lights) {
        float position[4];
        position[0] = model->PositionX; position[1] = model->PositionY; position[2] = model->PositionZ;
        for (std::uint32_t i = 0; i < static_cast<std::uint64_t>(model->BindingsLast - model->BindingsFirst); ++i) {
            auto* bindings = model->BindingsFirst;
            auto* object = static_cast<Hierarchy_Model_ACQ*>(bindings[i].Object);
            if (!object) continue;
            // The final mesh class has a constant Mesh -> Base type chain.
            if (mesh_table && materials::Table::Read(object)==mesh_table) continue;
            // signature from call site 0x14012c3a7, rule 14: rdx is the
            // binding array; xmm1 held Y but was stored to position before
            // the call. rcx receiver; full rax is the type descriptor.
            auto* type = Virtual_ACQ<Type_Info_ACQ* (*)(void*, Bone_Binding_ACQ*)>(object, 4)(object, bindings);
            while (type && type != reinterpret_cast<const Type_Info_ACQ*>(Light_Renderable_Type())) type = type->Parent;
            if (!type) continue;
            if (Disabled(object) || (object->Flags & 0xd)) continue;
            if (!coefficients) {
                if(lighting->Count<0||lighting->Count>=4096||!lighting->Stack[lighting->Depth])throw std::out_of_range("Hierarchy lighting records");
                const float* source = lighting->Stack[lighting->Depth];
                float* target = lighting->Coefficients[lighting->Count];
                // Original copies 27 dwords in ascending order, including
                // when source aliases the destination coefficient record.
                for (std::size_t j = 0; j != 27; ++j) std::memcpy(target + j, source + j, sizeof(float));
                const auto record = lighting->Count;
                lighting->Count = record + 1;
                coefficients = lighting->Coefficients[record];
                lighting->Stack[lighting->Depth + 1] = coefficients;
                ++lighting->Depth;
            }
            Accumulate_Hierarchy_Light(object, position, coefficients);
        }
    }
    for (std::uint32_t i = 0; i < static_cast<std::uint64_t>(model->BindingsLast - model->BindingsFirst); ++i) {
        void* object = model->BindingsFirst[i].Object;
        const auto bone=model->BindingsFirst[i].Index;
        tick_transforms::Binding binding(context,self,model->Metadata,object,bone,i);
        if (tick_transforms::rendering && tick_transforms::journal &&
            tick_transforms::journal->sky==reinterpret_cast<std::uintptr_t>(model->Metadata) &&
            tick_attachments::Known(self)) {
            if (const auto* source=binding.Facing()) {
                const auto& current=*static_cast<const Hierarchy_Model*>(self);
                const auto* view=static_cast<const Context_View_ACQ*>(context)->View;
                tick_transforms::Sky_Bones::Entry actual{};
                if (view && !view->DisableBillboards && !(current.Flags[0]&0x20) &&
                    sky_links::Describe(current,i,source->key.root,actual) &&
                    actual.key==source->key && actual.parent==source->parent && actual.playback==source->playback &&
                    actual.source.kind==source->source.kind &&
                    !std::memcmp(&actual.source.offset,&source->source.offset,sizeof(float))) {
                    auto& recipe=binding.facing;
                    static_cast<sky_facing::Source&>(recipe)=source->source;
                    std::memcpy(recipe.view,view->Transform.Values,48);
                    const auto* light=recipe.kind==6 ? Lighting_Field<float,0x140a700e8>() :
                                                       Lighting_Field<float,0x140a70148>();
                    if (scene_lights::active && scene_lights::active->Direction(light,recipe.light))
                        binding.facing_root=actual.key.root;
                }
            }
        }
        // BeforeRender and modifiers have completed. They can change a
        // previously evaluated attachment without making its root dirty.
        if (object && tick_transforms::rendering && tick_transforms::journal &&
            tick_transforms::journal->prepared && tick_attachments::Known(self)) {
            const auto& current=*static_cast<const Hierarchy_Model*>(self);
            const auto child=collect ? binding.Matrix() :
                tick_transforms::Token(reinterpret_cast<std::uintptr_t>(object)+0x38);
            tick_transforms::Playback playback{};
            if (current.Mode==1) {
                playback={tick_transforms::Token(reinterpret_cast<std::uintptr_t>(current.ClipA)),
                    animation::Pose_Session::Generation(),std::bit_cast<unsigned>(current.FrameA)};
            }
            const auto valid=[&] { return tick_attachments::Pose_Binding(current,i,bone,object); };
            if (collect) binding.Check_Playback(child,playback,collect==2,valid);
            else if (!tick_transforms::Matches_Playback(child,playback) || !valid())
                tick_transforms::Revoke(child);
        }
        if (mesh_table && materials::Table::Read(object)==mesh_table &&
            Queue_Published_Mesh(*static_cast<Renderable_Mesh*>(object),context,
                                 *static_cast<Hierarchy_Model*>(self),i)) continue;
        // signature from call site 0x14012c5c5: rcx child, rdx context;
        // slot 8 render, all other values are volatile from preceding calls.
        Virtual_ACQ<void (*)(void*, void*)>(object, 8)(object, context);
    }
    Set_Context_Flags(context, saved_flags);
    restore.Complete=true;
    render->ModifierCount -= pushed_modifiers;
    --render->SkeletonDepth;
    --colors->Depth;
    if (coefficients) {
        lighting->Stack[lighting->Depth + 1] = nullptr;
        --lighting->Depth;
    }
}
}
