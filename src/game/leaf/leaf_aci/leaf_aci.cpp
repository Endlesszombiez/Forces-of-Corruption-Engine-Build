#include "game/statics/allocation.hpp"
#include "game/render/transform_state.hpp"
#include "game/render/renderable.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/threading/thread_identity.hpp"
// Cable ribbon geometry and render tasks. Descriptive names are original-name unknown.
#include "core/hook.hpp"
#include "game/leaf/leaf_aci/leaf_api_aci.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

namespace {
struct Vec3_ACI { float X, Y, Z; };
static_assert(sizeof(Vec3_ACI) == 12);
static_assert(offsetof(Vec3_ACI, X) == 0);
static_assert(offsetof(Vec3_ACI, Y) == 4);
static_assert(offsetof(Vec3_ACI, Z) == 8);
struct Matrix34_ACI { float Row[3][4]; };
struct Matrix44_ACI { float Row[4][4]; };
static_assert(sizeof(Matrix34_ACI) == 0x30);
static_assert(sizeof(Matrix44_ACI) == 0x40);
static_assert(offsetof(Matrix34_ACI, Row) == 0);
static_assert(offsetof(Matrix44_ACI, Row) == 0);
// CameraClass: the layouts used by 0x140170630 and the projection loops.
struct Camera_ACI {
    Matrix34_ACI World;
    float Near;
    std::uint8_t Unknown34[0x10];
    std::int32_t ProjectionType;
    float Fov, Aspect, Left, Right, Bottom, Top;
    std::uint8_t Unknown60[0x24];
    Matrix34_ACI View;
    Matrix44_ACI Projection;
};
static_assert(offsetof(Camera_ACI, World) == 0);
static_assert(offsetof(Camera_ACI, Near) == 0x30);
static_assert(offsetof(Camera_ACI, ProjectionType) == 0x44);
static_assert(offsetof(Camera_ACI, Fov) == 0x48);
static_assert(offsetof(Camera_ACI, Aspect) == 0x4c);
static_assert(offsetof(Camera_ACI, Left) == 0x50);
static_assert(offsetof(Camera_ACI, Right) == 0x54);
static_assert(offsetof(Camera_ACI, Bottom) == 0x58);
static_assert(offsetof(Camera_ACI, Top) == 0x5c);
static_assert(offsetof(Camera_ACI, View) == 0x84);
static_assert(offsetof(Camera_ACI, Projection) == 0xb4);
// 60-byte centerline node, established by 0x1407b71a0/5620/59c0.
struct Cable_Node_ACI {
    Vec3_ACI Position, Screen, NearPlane;
    float Unknown24;
    Vec3_ACI Side;
    float U, SegmentLength;
};
static_assert(sizeof(Cable_Node_ACI) == 0x3c);
static_assert(offsetof(Cable_Node_ACI, Position) == 0);
static_assert(offsetof(Cable_Node_ACI, Screen) == 0xc);
static_assert(offsetof(Cable_Node_ACI, NearPlane) == 0x18);
static_assert(offsetof(Cable_Node_ACI, Side) == 0x28);
static_assert(offsetof(Cable_Node_ACI, U) == 0x34);
static_assert(offsetof(Cable_Node_ACI, SegmentLength) == 0x38);
// The 40-byte edge records copied by the two assigned vector helpers.
struct Cable_Edge_ACI { Vec3_ACI Position, Unclipped, Screen; float Clip; };
static_assert(sizeof(Cable_Edge_ACI) == 0x28);
static_assert(offsetof(Cable_Edge_ACI, Position) == 0);
static_assert(offsetof(Cable_Edge_ACI, Unclipped) == 0xc);
static_assert(offsetof(Cable_Edge_ACI, Screen) == 0x18);
static_assert(offsetof(Cable_Edge_ACI, Clip) == 0x24);
// al3DCable's ribbon state, embedded at +0x120 (render methods below).
struct Cable_Mesh_ACI {
    void* Texture;
    game_stl::String TextureName;
    float Width, Length;
    std::uint32_t Effect;
    std::uint8_t Unknown34[4];
    game_stl::Vector<Cable_Node_ACI> Nodes;
    std::uint8_t Unknown50[0x18];
    game_stl::Vector<Cable_Edge_ACI> Edges;
    Vec3_ACI StartCap, EndCap;
    std::uint8_t Unknown98[8];
    Camera_ACI** Camera;
    Matrix34_ACI CachedWorld;
    std::int32_t NodeCount, VertexStart, IndexStart;
    std::uint8_t UnknownE4[8];
    float TileLength;
    float TextureTransform[20];
    std::uint32_t Color;
    std::uint8_t Unknown144[5];
    std::uint8_t Dirty;
};
static_assert(offsetof(Cable_Mesh_ACI, Texture) == 0);
static_assert(offsetof(Cable_Mesh_ACI, TextureName) == 8);
static_assert(offsetof(Cable_Mesh_ACI, Width) == 0x28);
static_assert(offsetof(Cable_Mesh_ACI, Length) == 0x2c);
static_assert(offsetof(Cable_Mesh_ACI, Effect) == 0x30);
static_assert(offsetof(Cable_Mesh_ACI, Nodes) == 0x38);
static_assert(offsetof(Cable_Mesh_ACI, Edges) == 0x68);
static_assert(offsetof(Cable_Mesh_ACI, StartCap) == 0x80);
static_assert(offsetof(Cable_Mesh_ACI, EndCap) == 0x8c);
static_assert(offsetof(Cable_Mesh_ACI, Camera) == 0xa0);
static_assert(offsetof(Cable_Mesh_ACI, CachedWorld) == 0xa8);
static_assert(offsetof(Cable_Mesh_ACI, NodeCount) == 0xd8);
static_assert(offsetof(Cable_Mesh_ACI, VertexStart) == 0xdc);
static_assert(offsetof(Cable_Mesh_ACI, IndexStart) == 0xe0);
static_assert(offsetof(Cable_Mesh_ACI, TileLength) == 0xec);
static_assert(offsetof(Cable_Mesh_ACI, TextureTransform) == 0xf0);
static_assert(offsetof(Cable_Mesh_ACI, Color) == 0x140);
static_assert(offsetof(Cable_Mesh_ACI, Dirty) == 0x149);
// al3DCable (vtable 0x1408fce48), slot 9 = 0x1407b1bd0.
struct Cable_ACI {
    void** Vtable;
    std::uint8_t Unknown08[0xd0];
    Vec3_ACI** Points;
    Vec3_ACI** PointsEnd;
    std::uint8_t UnknownE8[0x20];
    void** Behaviors;
    void** BehaviorsEnd;
    std::uint8_t Unknown118[8];
    Cable_Mesh_ACI Mesh;
};
static_assert(offsetof(Cable_ACI, Vtable) == 0);
static_assert(offsetof(Cable_ACI, Points) == 0xd8);
static_assert(offsetof(Cable_ACI, PointsEnd) == 0xe0);
static_assert(offsetof(Cable_ACI, Behaviors) == 0x108);
static_assert(offsetof(Cable_ACI, BehaviorsEnd) == 0x110);
static_assert(offsetof(Cable_ACI, Mesh) == 0x120);
// al3DCableRenderTask, vtable 0x1408fcf18, slots 2 and 3.
struct Cable_Task_ACI {
    std::uint8_t Unknown00[0x10];
    Cable_ACI* Owner;
    std::uint8_t Unknown18[0x50];
    std::int32_t Buffer, First, Indices;
};
static_assert(offsetof(Cable_Task_ACI, Owner) == 0x10);
static_assert(offsetof(Cable_Task_ACI, Buffer) == 0x68);
static_assert(offsetof(Cable_Task_ACI, First) == 0x6c);
static_assert(offsetof(Cable_Task_ACI, Indices) == 0x70);
struct Type_Descriptor_ACI { void* Name; Type_Descriptor_ACI* Parent; };
static_assert(offsetof(Type_Descriptor_ACI, Parent) == 8);
struct Vertex_ACI { Vec3_ACI Position; std::uint32_t Color; float U, V; };
static_assert(sizeof(Vertex_ACI) == 0x18);
static_assert(offsetof(Vertex_ACI, Position) == 0);
static_assert(offsetof(Vertex_ACI, Color) == 0xc);
static_assert(offsetof(Vertex_ACI, U) == 0x10);
static_assert(offsetof(Vertex_ACI, V) == 0x14);

float Length_YX_ACI(Vec3_ACI v) { return std::sqrt((v.Y*v.Y + v.X*v.X) + v.Z*v.Z); }
Vec3_ACI Difference_ACI(Vec3_ACI a, Vec3_ACI b) { return {a.X-b.X,a.Y-b.Y,a.Z-b.Z}; }
Vec3_ACI Normalize_ACI(Vec3_ACI v) {
    const float length = Length_YX_ACI(v);
    if (length > 0.0f) { const float inverse = 1.0f/length; v.X *= inverse; v.Y *= inverse; v.Z *= inverse; }
    return v;
}
Vec3_ACI Normalize_Screen_XY_ACI(Vec3_ACI v) {
    const float length=Length_YX_ACI(v);
    if(length>0.0f) { const float inverse=1.0f/length; v.X=inverse*v.X; v.Y=inverse*v.Y; }
    return v;
}
bool Unordered_Equal_ACI(float a, float b) { return !(a < b) && !(a > b); }
void Copy_Edge_ACI(Cable_Edge_ACI* to, const Cable_Edge_ACI* from) {
    // Ten separate dword moves, including when source and destination overlap.
    to->Position.X=from->Position.X; to->Position.Y=from->Position.Y; to->Position.Z=from->Position.Z;
    to->Unclipped.X=from->Unclipped.X; to->Unclipped.Y=from->Unclipped.Y; to->Unclipped.Z=from->Unclipped.Z;
    to->Screen.X=from->Screen.X; to->Screen.Y=from->Screen.Y; to->Screen.Z=from->Screen.Z; to->Clip=from->Clip;
}
void Append_Edge_ACI(Cable_Mesh_ACI* mesh, Cable_Edge_ACI* edge) {
    if (mesh->Edges.Last == mesh->Edges.End) leaf::Grow_Cable_Edge_Vector_ACI(&mesh->Edges, mesh->Edges.Last, edge);
    else { Copy_Edge_ACI(mesh->Edges.Last,edge); ++mesh->Edges.Last; }
}
// Each affine dot keeps the original (x*a+y*b)+(z*c+d) association.
Vec3_ACI View_Point_ACI(const Camera_ACI* c, Vec3_ACI p, bool edge) {
    const auto& m=c->View.Row;
    const float x=edge ? p.Y*m[0][1]+p.X*m[0][0] : p.X*m[0][0]+p.Y*m[0][1];
    const float z=edge ? p.Y*m[2][1]+p.X*m[2][0] : p.X*m[2][0]+p.Y*m[2][1];
    return {x+(p.Z*m[0][2]+m[0][3]), (p.X*m[1][0]+p.Y*m[1][1])+(p.Z*m[1][2]+m[1][3]), z+(p.Z*m[2][2]+m[2][3])};
}
void Identity_ACI() {
    static constexpr std::uint32_t identity_words[12] = {
        0x3f800000u, 0u, 0u, 0u, 0u, 0x3f800000u, 0u, 0u,
        0u, 0u, 0x3f800000u, 0u
    };
    std::uint32_t identity[12]; // Original 0x30-byte stack-local Matrix3D.
    std::memcpy(identity,identity_words,sizeof(identity));
    leaf::Set_Matrix_And_Enable_SQ(identity);
}

void Set_Texture_ACI(void* texture) {
    // Recovered file-private function; no shared header declares it.
    reimpl::original<void(*)(std::int32_t,void*,std::uint8_t,std::uint8_t)>(0x14013d400)(0,texture,0,0);
}
void* Ensure_Texture_ACI(Cable_Mesh_ACI* mesh) {
    void* texture=mesh->Texture;
    if(!texture) {
        void* loaded=leaf::Find_Load_Texture_YI(*engine::graphics::Asset_Manager_Field<void*>(),mesh->TextureName.c_str(),1,1,0);
        texture=mesh->Texture;
        if(texture!=loaded) {
            if(texture) {
                // Signature from call site, 0x1407b42f2 / 0x1407b67a3:
                // rcx=old texture; rdx holds only its vtable, other registers volatile.
                using Release=void(*)(void*);
                (*static_cast<Release**>(texture))[1](texture);
            }
            mesh->Texture=loaded;
            texture=loaded;
            if(loaded) {
                // Signature from call site, 0x1407b4306 / 0x1407b67b7:
                // rcx=loaded texture, no other defined argument registers.
                using Retain=void(*)(void*);
                (*static_cast<Retain**>(loaded))[0](loaded);
                texture=mesh->Texture;
            }
        }
    }
    return texture;
}
void Fill_Cable_Mesh_ACI(Cable_Mesh_ACI* mesh,Vertex_ACI* vertices,std::uint16_t* indices) {
    // Common geometry in 0x1407b3bf0 and 0x1407b61a0, instruction for instruction.
    const float tile=mesh->TileLength;
    const float scale=Unordered_Equal_ACI(tile,0.0f) ? 1.0f : mesh->Length/tile;
    const auto first=mesh->Edges.First[0].Position, second=mesh->Edges.First[1].Position;
    vertices[0]={mesh->StartCap,mesh->Color,0,0.5f};
    vertices[1]={first,mesh->Color,0.0f,1.0f};
    vertices[2]={second,mesh->Color,0.0f,0.0f};
    indices[0]=1; indices[1]=0; indices[2]=2;
    const auto& world=(*mesh->Camera)->World.Row;
    const Vec3_ACI eye={world[0][3],world[1][3],world[2][3]};
    std::int32_t vertex=3,index=3;
    std::uint16_t a=1,b=2;
    for(std::uint32_t i=1;static_cast<std::uint64_t>(i)<mesh->Nodes.size();++i) {
        const auto pair=static_cast<std::uint64_t>(i)*2;
        const auto* edge=mesh->Edges.First+pair;
        const auto left=edge[0].Position,right=edge[1].Position;
        const float u=scale*mesh->Nodes.First[i].U;
        const Vec3_ACI rightMid={(right.X+edge[-2].Position.X)*0.5f-eye.X,
                                (right.Y+edge[-2].Position.Y)*0.5f-eye.Y,
                                (right.Z+edge[-2].Position.Z)*0.5f-eye.Z};
        const Vec3_ACI leftMid={(left.X+edge[-1].Position.X)*0.5f-eye.X,
                               (left.Y+edge[-1].Position.Y)*0.5f-eye.Y,
                               (left.Z+edge[-1].Position.Z)*0.5f-eye.Z};
        const float rightDistance=(rightMid.X*rightMid.X+rightMid.Y*rightMid.Y)+rightMid.Z*rightMid.Z;
        const float leftDistance=(leftMid.X*leftMid.X+leftMid.Y*leftMid.Y)+leftMid.Z*leftMid.Z;
        vertices[vertex]={left,mesh->Color,u,1.0f-edge[0].Clip};
        vertices[vertex+1]={right,mesh->Color,u,edge[1].Clip};
        const auto c=static_cast<std::uint16_t>(b+1),d=static_cast<std::uint16_t>(b+2);
        indices[index]=a; indices[index+1]=b;
        if(rightDistance>leftDistance) {
            indices[index+2]=c; indices[index+3]=c; indices[index+4]=b; indices[index+5]=d;
        } else { // comiss/jbe includes unordered operands.
            indices[index+2]=d; indices[index+3]=a; indices[index+4]=d; indices[index+5]=c;
        }
        vertex+=2; index+=6; a=static_cast<std::uint16_t>(a+2); b=static_cast<std::uint16_t>(b+2);
    }
    vertices[vertex]={mesh->EndCap,mesh->Color,1.0f,0.5f};
    indices[index]=a; indices[index+1]=static_cast<std::uint16_t>(a+1); indices[index+2]=static_cast<std::uint16_t>(a+2);
}
void Debug_Vertex_ACI(Vertex_ACI& v,Vec3_ACI position,std::uint32_t color) { v.Position=position; v.Color=color; v.U=0; v.V=0; }
bool Is_Cable_ACI(Cable_ACI* cable) {
    // al3DCable slot 4, 0x14013b810, returns its type descriptor; rcx only.
    using GetType=Type_Descriptor_ACI*(*)(void*);
    auto* type=reinterpret_cast<GetType>(cable->Vtable[4])(cable);
    for(;type;type=type->Parent) if(reinterpret_cast<const void*>(type)==engine::graphics::Base_Renderable_Type() || type==reimpl::at<Type_Descriptor_ACI>(0x140a626d0)) return true;
    return false;
}
} // namespace

namespace leaf {
bool Equal_Float4_ACI(const float* first, const float* second) {
    // ucomiss/jne considers unordered operands equal (no jp branch).
    for (int i=0;i<4;++i) if (!Unordered_Equal_ACI(second[i],first[i])) return false;
    return true;
}
REIMPL_REPLACE(0x1407b7d10, leaf::Equal_Float4_ACI);

void* Copy_Cable_Edge_Range_ACI(void*, const void* first, const void* last, void* destination) {
    auto* out=static_cast<Cable_Edge_ACI*>(destination);
    for(auto* p=static_cast<const Cable_Edge_ACI*>(first);p!=last;++p,++out) Copy_Edge_ACI(out,p);
    return out;
}
REIMPL_REPLACE(0x1407b7f60, leaf::Copy_Cable_Edge_Range_ACI);
void Move_Cable_Edge_Range_ACI(void*, const void* first, const void* last, void* destination) {
    auto* out=static_cast<Cable_Edge_ACI*>(destination);
    for(auto* p=static_cast<const Cable_Edge_ACI*>(first);p!=last;++p,++out) Copy_Edge_ACI(out,p);
    // Rule 15: rax is only the loop comparison temporary.
}
REIMPL_REPLACE(0x1407b8080, leaf::Move_Cable_Edge_Range_ACI);
void* Grow_Cable_Edge_Vector_ACI(void* self, void* where, const void* value) {
    auto* v=static_cast<game_stl::Vector<Cable_Edge_ACI>*>(self);
    auto* position=static_cast<Cable_Edge_ACI*>(where);
    const auto index=position-v->First;
    const std::uint64_t size=v->size();
    constexpr std::uint64_t maximum=0x666666666666666;
    if(size==maximum) Throw_Container_Length_RX();
    const auto oldCapacity=v->capacity();
    auto capacity=maximum;
    if(oldCapacity<=maximum-(oldCapacity>>1)) {
        capacity=oldCapacity+(oldCapacity>>1);
        if(capacity<size+1) capacity=size+1;
    }
    auto* data=static_cast<Cable_Edge_ACI*>(statics::Allocate<40>(v,capacity));
    auto* inserted=data+index;
    Copy_Edge_ACI(inserted,static_cast<const Cable_Edge_ACI*>(value));
    if(position==v->Last) Move_Cable_Edge_Range_ACI(v,v->First,v->Last,data);
    else {
        Copy_Cable_Edge_Range_ACI(v,v->First,position,data);
        Copy_Cable_Edge_Range_ACI(v,position,v->Last,inserted+1);
    }
    reimpl::original<void(*)(void*,void*,std::uint64_t,std::uint64_t)>(0x1407b7df0)(v,data,size+1,capacity);
    return inserted;
}
REIMPL_REPLACE(0x1407b79d0, leaf::Grow_Cable_Edge_Vector_ACI);

void Build_Cable_End_ACI(void* self, std::int32_t index) {
    auto* mesh=static_cast<Cable_Mesh_ACI*>(self);
    if(!mesh->Camera) return;
    const auto& a=mesh->Nodes.First[index]; const auto& b=mesh->Nodes.First[static_cast<std::int64_t>(index)+1];
    const Vec3_ACI start=a.Position, finish=b.Position, near=a.NearPlane;
    Vec3_ACI direction=Difference_ACI(b.NearPlane,near);
    const float screen[2]={(a.Screen.Y-b.Screen.Y)+a.Screen.X,(b.Screen.X-a.Screen.X)+a.Screen.Y};
    Vec3_ACI world;
    Camera_Point_On_Near_Plane_BY(*mesh->Camera,screen,&world.X);
    Vec3_ACI side={-(near.X-world.X),-(near.Y-world.Y),-(near.Z-world.Z)};
    direction=Normalize_ACI(direction); side=Normalize_ACI(side);
    side.X*=mesh->Width; side.Y*=mesh->Width; side.Z*=mesh->Width;
    direction.X*=mesh->Width; direction.Y*=mesh->Width; direction.Z*=mesh->Width;
    const auto position=index==0 ? start : finish;
    // 0x1408fcf3c = -0.3f; 0x140800908 = +0.3f, checked from image bytes.
    const float factor=index==0 ? -0.3f : 0.3f;
    auto& cap=index==0 ? mesh->StartCap : mesh->EndCap;
    cap={direction.X*factor+position.X,direction.Y*factor+position.Y,direction.Z*factor+position.Z};
    Cable_Edge_ACI edge; // Screen is unwritten stack data in the original; intentionally not initialized.
    edge.Position={side.X+position.X,side.Y+position.Y,side.Z+position.Z};
    edge.Unclipped=edge.Position; edge.Clip=0.0f;
    Append_Edge_ACI(mesh,&edge);
    edge.Position={position.X-side.X,position.Y-side.Y,position.Z-side.Z};
    edge.Unclipped=edge.Position; edge.Clip=0.0f;
    Append_Edge_ACI(mesh,&edge);
}
REIMPL_REPLACE(0x1407b50a0, leaf::Build_Cable_End_ACI);

float* Cable_Side_Direction_ACI(void* self,float* result,std::int32_t index,std::uint8_t end) {
    auto* mesh=static_cast<Cable_Mesh_ACI*>(self);
    if(!mesh->Camera) { result[0]=0; result[1]=0; result[2]=0; return result; }
    auto* node=mesh->Nodes.First+index;
    float screen[2]; Vec3_ACI near;
    if(end) {
        screen[0]=(node->Screen.Y-node[1].Screen.Y)+node[1].Screen.X;
        screen[1]=(node[1].Screen.X-node->Screen.X)+node[1].Screen.Y;
        near=node[1].NearPlane;
    } else {
        const Vec3_ACI previous=Normalize_Screen_XY_ACI(Difference_ACI(node[-1].Screen,node->Screen));
        const Vec3_ACI next=Normalize_Screen_XY_ACI(Difference_ACI(node[1].Screen,node->Screen));
        screen[0]=node->Screen.X-(next.Y-previous.Y);
        screen[1]=(next.X-previous.X)+node->Screen.Y;
        near=node->NearPlane;
    }
    Vec3_ACI world;
    Camera_Point_On_Near_Plane_BY(*mesh->Camera,screen,&world.X);
    const auto side=Normalize_ACI(Difference_ACI(world,near));
    result[0]=side.X; result[1]=side.Y; result[2]=side.Z;
    return result;
}
REIMPL_REPLACE(0x1407b4d70, leaf::Cable_Side_Direction_ACI);

void Build_Cable_Join_ACI(void* self,std::int32_t index) {
    auto* mesh=static_cast<Cable_Mesh_ACI*>(self); if(!mesh->Camera) return;
    auto* node=mesh->Nodes.First+index;
    const auto previous=Normalize_ACI(Difference_ACI(node[-1].Position,node->Position));
    const auto next=Normalize_ACI(Difference_ACI(node[1].Position,node->Position));
    const auto delta=Difference_ACI(previous,next);
    // 0x1408007d4=2.0f; minss returns its second operand for unordered inputs.
    const float width=mesh->Width;
    const float radius=(2.0f/Length_YX_ACI(delta))*width;
    const float limit=width+width;
    const float scale=radius<limit ? radius : limit;
    Vec3_ACI side;
    Cable_Side_Direction_ACI(mesh,&side.X,index,0);
    side={scale*side.X,scale*side.Y,scale*side.Z};
    Cable_Edge_ACI edge; // Screen remains unwritten, as in the original frame.
    auto p=mesh->Nodes.First[index].Position;
    edge.Position={side.X+p.X,side.Y+p.Y,side.Z+p.Z}; edge.Unclipped=edge.Position; edge.Clip=0;
    Append_Edge_ACI(mesh,&edge);
    p=mesh->Nodes.First[index].Position;
    edge.Position={p.X-side.X,p.Y-side.Y,p.Z-side.Z}; edge.Unclipped=edge.Position; edge.Clip=0;
    Append_Edge_ACI(mesh,&edge);
    mesh->Nodes.First[index].Side=side;
}
REIMPL_REPLACE(0x1407b5620, leaf::Build_Cable_Join_ACI);

void Clip_Cable_Joins_ACI(void* self) {
    auto* mesh=static_cast<Cable_Mesh_ACI*>(self);
    mesh->NodeCount=static_cast<std::int32_t>(mesh->Nodes.size());
    for(std::uint32_t i=1;static_cast<std::uint64_t>(i)<mesh->Nodes.size();++i) {
        const auto offset=static_cast<std::uint64_t>(i-1)*2;
        auto* edges=mesh->Edges.First;
        auto& a=edges[offset]; auto& b=edges[offset+1]; auto& c=edges[offset+2]; auto& d=edges[offset+3];
        const Vec3_ACI ap=a.Position,bp=b.Position,cp=c.Position,dp=d.Position;
        const float ax=b.Screen.X-a.Screen.X, ay=b.Screen.Y-a.Screen.Y;
        const float bx=d.Screen.X-c.Screen.X, by=d.Screen.Y-c.Screen.Y;
        const float dx=a.Screen.X-c.Screen.X, dy=a.Screen.Y-c.Screen.Y;
        const float determinant=ax*by-ay*bx;
        // ucomiss/je also rejects unordered determinants.
        if(Unordered_Equal_ACI(determinant,0.0f)) continue;
        const float inverse=1.0f/determinant;
        const float t=(bx*dy-by*dx)*inverse;
        const float u=(ax*dy-ay*dx)*inverse;
        if(!(t>=0.0f) || t>1.0f || !(u>=0.0f) || u>1.0f) continue;
        if(t>=0.5f) { // 0x1408007c0, checked.
            const float amount=1.0f-t;
            Vec3_ACI p={bp.X-(bp.X-ap.X)*amount,bp.Y-(bp.Y-ap.Y)*amount,bp.Z-(bp.Z-ap.Z)*amount};
            b.Position=p;
            const float base=Length_YX_ACI(Difference_ACI(b.Unclipped,a.Unclipped));
            const float current=Length_YX_ACI(Difference_ACI(p,a.Unclipped));
            b.Clip=1.0f-(1.0f/base)*current;
        } else {
            Vec3_ACI p={ap.X-(ap.X-bp.X)*t,ap.Y-(ap.Y-bp.Y)*t,ap.Z-(ap.Z-bp.Z)*t};
            a.Position=p;
            const float base=Length_YX_ACI(Difference_ACI(a.Unclipped,b.Unclipped));
            const float current=Length_YX_ACI(Difference_ACI(p,b.Unclipped));
            a.Clip=1.0f-(1.0f/base)*current;
        }
        // The original reloads the vector pointer between the two sides.
        edges=mesh->Edges.First;
        auto& secondA=edges[offset+2]; auto& secondB=edges[offset+3];
        if(u>=0.5f) {
            const float amount=1.0f-u;
            Vec3_ACI p={dp.X-(dp.X-cp.X)*amount,dp.Y-(dp.Y-cp.Y)*amount,dp.Z-(dp.Z-cp.Z)*amount};
            secondB.Position=p;
            const float base=Length_YX_ACI(Difference_ACI(secondB.Unclipped,secondA.Unclipped));
            const float current=Length_YX_ACI(Difference_ACI(p,secondA.Unclipped));
            secondB.Clip=1.0f-(1.0f/base)*current;
        } else {
            Vec3_ACI p={cp.X-(cp.X-dp.X)*u,cp.Y-(cp.Y-dp.Y)*u,cp.Z-(cp.Z-dp.Z)*u};
            secondA.Position=p;
            const float base=Length_YX_ACI(Difference_ACI(secondA.Unclipped,secondB.Unclipped));
            const auto delta=Difference_ACI(p,secondB.Unclipped);
            // 0x1407b70d5 sums x*x + y*y on this path, unlike the other three.
            const float current=std::sqrt((delta.X*delta.X+delta.Y*delta.Y)+delta.Z*delta.Z);
            secondA.Clip=1.0f-(1.0f/base)*current;
        }
    }
    // Rule 15: return register holds a loop/count temporary.
}
REIMPL_REPLACE(0x1407b6ae0, leaf::Clip_Cable_Joins_ACI);

void Project_Cable_Nodes_ACI(void* self) {
    auto* mesh=static_cast<Cable_Mesh_ACI*>(self);
    if(!mesh->Camera || !*mesh->Camera) return;
    const auto* camera=*mesh->Camera;
    for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<mesh->Nodes.size();++i) {
        auto* nodes=mesh->Nodes.First;
        const auto v=View_Point_ACI(camera,nodes[i].Position,false);
        const auto& m=camera->Projection.Row;
        const float x=(v.Y*m[0][1]+v.X*m[0][0])+(v.Z*m[0][2]+m[0][3]);
        const float y=(v.X*m[1][0]+v.Y*m[1][1])+(v.Z*m[1][2]+m[1][3]);
        nodes[i].Screen={x,y,(v.Y*m[2][1]+v.X*m[2][0])+(v.Z*m[2][2]+m[2][3])};
        const float w=(v.Y*m[3][1]+v.X*m[3][0])+(v.Z*m[3][2]+m[3][3]);
        const float inverse=1.0f/w;
        nodes[i].Screen.Y=y*inverse; nodes[i].Screen.X=x*inverse; nodes[i].Screen.Z=0;
        nodes=mesh->Nodes.First;
        const auto screen=nodes[i].Screen;
        const auto mode=camera->ProjectionType;
        float left=-1.0f,right=1.0f,bottom=-1.0f,top=1.0f;
        if(mode==0) {
            right=std::tan(camera->Fov*0.5f);
            top=right/camera->Aspect; left=-right; bottom=-top;
        } else if(mode==1) { left=camera->Left; right=camera->Right; bottom=camera->Bottom; top=camera->Top; }
        float px=(((screen.X+1.0f)*0.5f)*(right-left))+left;
        float py=(((screen.Y+1.0f)*0.5f)*(top-bottom))+bottom;
        const float near=camera->Near;
        if(mode==0) {px*=near;py*=near;}
        const float pz=-near;
        const auto& world=camera->World.Row;
        nodes[i].NearPlane.X=(px*world[0][0]+py*world[0][1])+(pz*world[0][2]+world[0][3]);
        nodes[i].NearPlane.Y=(px*world[1][0]+py*world[1][1])+(pz*world[1][2]+world[1][3]);
        nodes[i].NearPlane.Z=(px*world[2][0]+py*world[2][1])+(pz*world[2][2]+world[2][3]);
    }
    // Constants: +1 at 0x1407ffaf8, -1 at 0x14080080c, 0.5 at 0x1408007c0.
}
REIMPL_REPLACE(0x1407b71a0, leaf::Project_Cable_Nodes_ACI);

void Project_Cable_Edges_ACI(void* self) {
    auto* mesh=static_cast<Cable_Mesh_ACI*>(self);
    if(!mesh->Camera || !*mesh->Camera) return;
    const auto* camera=*mesh->Camera;
    for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<mesh->Edges.size();++i) {
        auto& edge=mesh->Edges.First[i];
        const auto v=View_Point_ACI(camera,edge.Position,true);
        const auto& m=camera->Projection.Row;
        const float x=(v.Y*m[0][1]+v.X*m[0][0])+(v.Z*m[0][2]+m[0][3]);
        const float y=(v.Y*m[1][1]+v.X*m[1][0])+(v.Z*m[1][2]+m[1][3]);
        edge.Screen={x,y,(v.X*m[2][0]+v.Y*m[2][1])+(v.Z*m[2][2]+m[2][3])};
        const float w=(v.X*m[3][0]+v.Y*m[3][1])+(v.Z*m[3][2]+m[3][3]);
        const float inverse=1.0f/w;
        edge.Screen.X=x*inverse; edge.Screen.Y=y*inverse; edge.Screen.Z=0;
    }
}
REIMPL_REPLACE(0x1407b75a0, leaf::Project_Cable_Edges_ACI);

void Rebuild_Cable_ACI(void* self) {
    auto* mesh=static_cast<Cable_Mesh_ACI*>(self);
    if(mesh->Edges.size()!=0) mesh->Edges.Last=mesh->Edges.First;
    const auto count=static_cast<std::int32_t>(mesh->Nodes.size());
    if(count>2) {
        Project_Cable_Nodes_ACI(mesh);
        Build_Cable_End_ACI(mesh,0);
        mesh->Nodes.First[0].U=0;
        std::int32_t i=1; float distance=0;
        for(;i<count-1;++i) {
            Build_Cable_Join_ACI(mesh,i);
            distance+=mesh->Nodes.First[i].SegmentLength;
            mesh->Nodes.First[i].U=distance/mesh->Length;
        }
        Build_Cable_End_ACI(mesh,count-2);
        mesh->Nodes.First[i].U=1.0f;
        Project_Cable_Edges_ACI(mesh);
        Clip_Cable_Joins_ACI(mesh);
    }
}
REIMPL_REPLACE(0x1407b59c0, leaf::Rebuild_Cable_ACI);

void Update_Cable_Camera_ACI(void* self,void* camera) {
    auto* mesh=static_cast<Cable_Mesh_ACI*>(self);
    if(static_cast<std::int32_t>(mesh->Nodes.size())<=0) return;
    mesh->Camera=static_cast<Camera_ACI**>(camera);
    const auto world=(*mesh->Camera)->World;
    bool rebuild=mesh->Dirty!=0;
    if(!rebuild) {
        bool equal=true;
        for(int row=0;row<2 && equal;++row) for(int col=0;col<4;++col) {
            if(!Unordered_Equal_ACI(world.Row[row][col],mesh->CachedWorld.Row[row][col])) { equal=false; break; }
        }
        if(equal) rebuild=Equal_Float4_ACI(mesh->CachedWorld.Row[2],world.Row[2]);
    }
    // Original quirk: unchanged camera (or Dirty), rather than changed camera, rebuilds.
    if(rebuild) {
        Rebuild_Cable_ACI(mesh);
        mesh->Dirty=0;
    }
    mesh->CachedWorld=world;
    // Rule 15: all returns leave residual rax.
}
REIMPL_REPLACE(0x1407b49a0, leaf::Update_Cable_Camera_ACI);

void Draw_Cable_Debug_Edges_ACI(void* self) {
    auto* mesh=static_cast<Cable_Mesh_ACI*>(self);
    if(!*reimpl::at<std::uint8_t>(0x140b3cd65)) return;
    const auto count=static_cast<std::int32_t>(mesh->Nodes.size()); if(count<=2) return;
    std::uint64_t address;
    const auto allocation=static_cast<std::int32_t>((static_cast<std::uint32_t>(mesh->Edges.size())+static_cast<std::uint32_t>(count))*2-2);
    Add_Int_To_Indexed_Entry_And_Lock(allocation,&address);
    auto* vertices=reinterpret_cast<Vertex_ACI*>(address);
    std::uint32_t written=0;
    for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<mesh->Nodes.size();++i) {
        const auto center=mesh->Nodes.First[i].Position;
        const auto edge=static_cast<std::uint64_t>(i)*2;
        Debug_Vertex_ACI(vertices[written],mesh->Edges.First[edge].Position,0xffff0000);
        Debug_Vertex_ACI(vertices[written+1],center,0xffff0000);
        Debug_Vertex_ACI(vertices[written+2],center,0xff0000ff);
        Debug_Vertex_ACI(vertices[written+3],mesh->Edges.First[edge+1].Position,0xff0000ff);
        written+=4;
    }
    // The original unrolls four links at a time; source and destination are independent arrays.
    for(std::int32_t i=0;i<count-1;++i) {
        Debug_Vertex_ACI(vertices[written],mesh->Nodes.First[i].Position,0xff00ff00);
        Debug_Vertex_ACI(vertices[written+1],mesh->Nodes.First[static_cast<std::int64_t>(i)+1].Position,0xff00ff00);
        written+=2;
    }
    Set_Texture_ACI(nullptr);
    Bump_Slot_B_Then_Tail_14017fc70(3,0,0,0);
    // Rule 15: the residual draw return is not a deliberate result.
}
REIMPL_REPLACE(0x1407b5b00, leaf::Draw_Cable_Debug_Edges_ACI);

void Draw_Cable_Debug_Nodes_ACI(void* self) {
    auto* mesh=static_cast<Cable_Mesh_ACI*>(self);
    const auto count=static_cast<std::int32_t>(mesh->Nodes.size());
    std::uint64_t address;
    Add_Int_To_Indexed_Entry_And_Lock(static_cast<std::int32_t>(static_cast<std::uint32_t>(count)*6),&address);
    auto* vertices=reinterpret_cast<Vertex_ACI*>(address);
    for(std::int32_t i=0;i<count;++i) {
        const auto p=mesh->Nodes.First[i].Position;
        auto* v=vertices+static_cast<std::int64_t>(i)*6;
        Debug_Vertex_ACI(v[0],{p.X,p.Y-2.0f,p.Z},0xff7f7fff);
        Debug_Vertex_ACI(v[1],{p.X,p.Y+2.0f,p.Z},0xff7f7fff);
        Debug_Vertex_ACI(v[2],{p.X-2.0f,p.Y,p.Z},0xff7f7fff);
        Debug_Vertex_ACI(v[3],{p.X+2.0f,p.Y,p.Z},0xff7f7fff);
        Debug_Vertex_ACI(v[4],{p.X,p.Y,p.Z-2.0f},0xff7f7fff);
        Debug_Vertex_ACI(v[5],{p.X,p.Y,p.Z+2.0f},0xff7f7fff);
    }
    Set_Texture_ACI(nullptr);
    Bump_Slot_B_Then_Tail_14017fc70(3,0,0,0);
    // Rule 15, as above.
}
REIMPL_REPLACE(0x1407b5fd0, leaf::Draw_Cable_Debug_Nodes_ACI);

void Draw_Cable_Mesh_ACI(void* self) {
    auto* mesh=static_cast<Cable_Mesh_ACI*>(self);
    const auto count=static_cast<std::uint32_t>(mesh->Nodes.size()); if(count<=2) return;
    Vertex_ACI* vertices; std::uint16_t* indices;
    // The out locals are qwords; 0x14017fc10 writes exactly one pointer to each.
    reimpl::original<bool(*)(std::int32_t,void*,std::int32_t,void*)>(0x14013d4a0)(static_cast<std::int32_t>(count*2+2),&vertices,static_cast<std::int32_t>(count*6),&indices);
    Fill_Cable_Mesh_ACI(mesh,vertices,indices);
    Set_Texture_ACI(Ensure_Texture_ACI(mesh));
    Set_Global_Stage_Transform_RX(0,1,mesh->TextureTransform);
    Bump_Slot_B_Then_Tail_14017fc70(0,mesh->Effect,0,1);
    Set_Global_Stage_Transform_RX(0,0,nullptr);
    // Rule 15: returns the residual of the final state-setting call.
}
REIMPL_REPLACE(0x1407b61a0, leaf::Draw_Cable_Mesh_ACI);

void Draw_Cable_ACI(void* self,void* camera) {
    Identity_ACI();
    Update_Cable_Camera_ACI(self,camera);
    Draw_Cable_Debug_Edges_ACI(self);
    Draw_Cable_Debug_Nodes_ACI(self);
    Draw_Cable_Mesh_ACI(self);
    // Rule 15: this whole rendering chain returns no deliberate value.
}
REIMPL_REPLACE(0x1407b3b10, leaf::Draw_Cable_ACI);

void Submit_Cable_Buffers_ACI(void* self,std::uintptr_t,std::int32_t buffer,std::int32_t indices) {
    auto* mesh=static_cast<Cable_Mesh_ACI*>(self);
    if(mesh->VertexStart==-1 || mesh->IndexStart==-1) return;
    Identity_ACI();
    const auto count=static_cast<std::uint32_t>(mesh->Nodes.size()); if(count<=2) return;
    Set_Texture_ACI(Ensure_Texture_ACI(mesh));
    Set_Global_Stage_Transform_RX(0,1,mesh->TextureTransform);
    Draw_Buffer_Primitives_SO(buffer,static_cast<std::uint32_t>(mesh->VertexStart),indices,static_cast<std::uint32_t>(mesh->IndexStart),count*2+2,count*2,0,mesh->Effect,0,1);
    Set_Global_Stage_Transform_RX(0,0,nullptr);
    mesh->VertexStart=-1; mesh->IndexStart=-1;
    // Rule 15: all paths return only residual rax.
}
REIMPL_REPLACE(0x1407b4200, leaf::Submit_Cable_Buffers_ACI);

void Submit_Cable_Render_Task_ACI(void* self,void* camera) {
    auto* task=static_cast<Cable_Task_ACI*>(self);
    if(task->Owner && Is_Cable_ACI(task->Owner) && task->Buffer!=-1 && task->Indices!=-1)
        Submit_Cable_Buffers_ACI(&task->Owner->Mesh,reinterpret_cast<std::uintptr_t>(camera),task->Buffer,task->Indices);
    // Rule 15: al3DCableRenderTask slot 2 (0x1408fcf18), residual returns.
}
REIMPL_REPLACE(0x1407b2bc0, leaf::Submit_Cable_Render_Task_ACI);

bool Set_Cable_Node_ACI(void* self,std::uint32_t index,const float* position,std::uint8_t force) {
    auto* mesh=static_cast<Cable_Mesh_ACI*>(self);
    if(!force) {
        // 0x1407fd358: GetCurrentThreadId, import name verified against the PE IAT.
        const auto thread=(*reimpl::at<std::uint32_t(*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))();
        if(thread==*engine::threading::Main_Id_Field<std::uint32_t>() && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()) return false;
    }
    const auto count=static_cast<std::uint32_t>(mesh->Nodes.size());
    // Original permits index==count, writing to the reserved element immediately past Last.
    if(count==0 || index>count) return false;
    auto& p=mesh->Nodes.First[index].Position;
    p.X=position[0];p.Y=position[1];p.Z=position[2];mesh->Dirty=1;
    return true;
}
REIMPL_REPLACE(0x1407b4840, leaf::Set_Cable_Node_ACI);

void Prepare_Cable_Buffers_ACI(void* self,void* camera) {
    auto* mesh=static_cast<Cable_Mesh_ACI*>(self);
    Update_Cable_Camera_ACI(mesh,camera);
    const auto count=static_cast<std::uint32_t>(mesh->Nodes.size()); if(count<=2) return;
    Vertex_ACI* vertices; std::uint16_t* indices;
    reimpl::original<std::uint32_t(*)(std::int32_t,void*,std::int32_t*)>(0x14013d6d0)(static_cast<std::int32_t>(count*2+2),&vertices,&mesh->VertexStart);
    reimpl::original<std::uint32_t(*)(std::int32_t,void*,std::int32_t*)>(0x14013d690)(static_cast<std::int32_t>(count*6),&indices,&mesh->IndexStart);
    if(mesh->VertexStart!=-1 && mesh->IndexStart!=-1) Fill_Cable_Mesh_ACI(mesh,vertices,indices);
    // Rule 15: output vertex/index stores are the only deliberate outputs.
}
REIMPL_REPLACE(0x1407b3bf0, leaf::Prepare_Cable_Buffers_ACI);

void Prepare_Cable_ACI(void* self,void* camera) {
    auto* cable=static_cast<Cable_ACI*>(self);
    const auto count=static_cast<std::int32_t>(cable->PointsEnd-cable->Points);
    if(count<=0) return;
    for(std::int64_t i=0;i<count;++i) {
        const auto p=*cable->Points[i];
        Set_Cable_Node_ACI(&cable->Mesh,static_cast<std::uint32_t>(i),&p.X,1);
    }
    Prepare_Cable_Buffers_ACI(&cable->Mesh,camera);
}
REIMPL_REPLACE(0x1407b1cf0, leaf::Prepare_Cable_ACI);

void Render_Cable_ACI(void* self,void* camera) {
    auto* cable=static_cast<Cable_ACI*>(self);
    if(*reimpl::at<std::uint8_t>(0x140b3cd64)) {
        const auto count=static_cast<std::int32_t>(cable->BehaviorsEnd-cable->Behaviors);
        for(std::int64_t i=0;i<count;++i) {
            auto* behavior=cable->Behaviors[i];
            // Signature from call site 0x1407b1c1e, slot 8: rcx=behavior;
            // rdx still holds this function's camera on the first iteration only.
            using Draw=void(*)(void*,void*);
            (*static_cast<Draw**>(behavior))[8](behavior,i==0 ? camera : nullptr);
        }
    }
    const auto count=static_cast<std::int32_t>(cable->PointsEnd-cable->Points);
    if(count<=0) return;
    for(std::int64_t i=0;i<count;++i) {
        const auto p=*cable->Points[i];
        Set_Cable_Node_ACI(&cable->Mesh,static_cast<std::uint32_t>(i),&p.X,0);
    }
    Draw_Cable_ACI(&cable->Mesh,camera);
    // Rule 15: al3DCable slot 9 (0x1408fce48), rendering has no result.
}
REIMPL_REPLACE(0x1407b1bd0, leaf::Render_Cable_ACI);

void Prepare_Cable_Render_Task_ACI(void* self,void* camera,std::int32_t buffer,std::int32_t first,std::int32_t indices) {
    auto* task=static_cast<Cable_Task_ACI*>(self);
    auto* cable=task->Owner;
    if(!cable || !Is_Cable_ACI(cable)) return;
    task->Indices=indices; task->Buffer=buffer; task->First=first;
    const auto count=static_cast<std::int32_t>(cable->PointsEnd-cable->Points);
    if(count<=0) return;
    for(std::int64_t i=0;i<count;++i) {
        const auto p=*cable->Points[i];
        Set_Cable_Node_ACI(&cable->Mesh,static_cast<std::uint32_t>(i),&p.X,1);
    }
    Prepare_Cable_Buffers_ACI(&cable->Mesh,camera);
    // Rule 15: al3DCableRenderTask slot 3 (0x1408fcf18).
}
REIMPL_REPLACE(0x1407b2c50, leaf::Prepare_Cable_Render_Task_ACI);
} // namespace leaf
