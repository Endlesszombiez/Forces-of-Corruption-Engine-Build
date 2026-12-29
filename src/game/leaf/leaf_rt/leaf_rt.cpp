#include "game/modes/threat_query.hpp"
#include "game/leaf/leaf_acj/leaf_api_acj.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ach/leaf_api_ach.hpp"
#include "game/leaf/leaf_acl/leaf_api_acl.hpp"
#include "game/leaf/leaf_rt/leaf_api_rt.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_rs/leaf_api_rs.hpp"
#include "game/leaf/leaf_rr/leaf_api_rr.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_mv/leaf_api_mv.hpp"
#include "game/leaf/leaf_rq/leaf_api_rq.hpp"
#include "game/leaf/leaf_rk/leaf_api_rk.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/anim/animation_math.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

namespace {
// Original names unknown. Fields and strides follow the assigned disassemblies.
struct Lua_Query { std::uint8_t Pad[0x98]; void* Player; };
static_assert(offsetof(Lua_Query,Player)==0x98);
struct Threat_Grid {
    std::uint8_t Pad[0xa0]; float OriginX,OriginY; std::uint8_t PadA8[8];
    std::int32_t Width,Height; float CellX,CellY; std::uint8_t PadC0[8]; std::uint64_t Mask;
};
static_assert(offsetof(Threat_Grid,OriginX)==0xa0);
static_assert(offsetof(Threat_Grid,OriginY)==0xa4);
static_assert(offsetof(Threat_Grid,Width)==0xb0);
static_assert(offsetof(Threat_Grid,Height)==0xb4);
static_assert(offsetof(Threat_Grid,CellX)==0xb8);
static_assert(offsetof(Threat_Grid,CellY)==0xbc);
static_assert(offsetof(Threat_Grid,Mask)==0xc8);
struct Cell_Node { Cell_Node* Next; Cell_Node* Previous; std::uint32_t Coordinates; };
static_assert(offsetof(Cell_Node,Next)==0);
static_assert(offsetof(Cell_Node,Coordinates)==0x10);
struct Cell_List { std::uint64_t Unknown; Cell_Node* Head; };
static_assert(offsetof(Cell_List,Head)==8);
float* Invalid_Position(float* result) {
    result[0]=1.0e18f; result[1]=1.0e18f; result[2]=1.0e18f; return result;
}
float* Cell_Position(Threat_Grid* grid,float* result,std::int32_t x,std::int32_t y) {
    const float top=grid->OriginY;
    result[2]=0.0f;
    const float cy=(static_cast<float>(y)+0.5f)*grid->CellY;
    const float cx=(static_cast<float>(x)+0.5f)*grid->CellX;
    const float py=top-cy, px=cx+grid->OriginX;
    result[1]=py; result[0]=px; return result;
}
std::int32_t Truncate(float value) { return _mm_cvtt_ss2si(_mm_set_ss(value)); }
}
namespace leaf {
bool Query_Category_Weight_RT(void* self,void* table,double* result,std::uint8_t desired) {
    auto* query=static_cast<Lua_Query*>(self);
    if(!query->Player) return false;
    *result=0.0;
    std::uint64_t categories=~std::uint64_t{0};
    Lookup_Lua_Pointer_Bits_NL(table,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c60>(),&categories);
    std::uint64_t bits=0;
    Lookup_Lua_Number_Bits_NL(table,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c64>(),&bits);
    double factor; std::memcpy(&factor,&bits,sizeof(factor));
    if(void* manager=*engine::modes::Tactical_Perception_Grid_Field<void*>())
        *result=static_cast<double>(Sum_Category_Weights_RS(manager,categories,query->Player,desired,static_cast<float>(factor)));
    return true;
}
REIMPL_REPLACE(0x1407356f0,leaf::Query_Category_Weight_RT);

float* Best_List_Threat_Cell_RT(void* self,float* result,void* cells,std::uint64_t mask,void* player) {
    auto* grid=static_cast<Threat_Grid*>(self);
    if(!(grid->Mask&mask)) return Invalid_Position(result);
    auto* list=static_cast<Cell_List*>(cells);
    engine::modes::ThreatQuery query(self,mask,player,1,0.0f,nullptr,nullptr);
    std::int32_t bestX=-1,bestY=-1; float best=-1.0f;
    for(auto* node=list->Head->Next;node!=list->Head;node=node->Next) {
        const auto x=static_cast<std::int32_t>(node->Coordinates&0xffff);
        const auto y=static_cast<std::int32_t>(node->Coordinates>>16);
        const float score=query.Score(x,y);
        if(score>best) { best=score; bestX=x; bestY=y; }
        else if(score==best && leaf_h::Random_Unit()>0.5f) { bestX=x; bestY=y; }
    }
    return bestX!=-1 && bestY!=-1 ? Cell_Position(grid,result,bestX,bestY) : Invalid_Position(result);
}
REIMPL_REPLACE(0x1406556c0,leaf::Best_List_Threat_Cell_RT);

float* Best_Rectangle_Threat_Cell_RT(void* self,float* result,const float* rectangle,std::uint64_t mask,void* player) {
    auto* grid=static_cast<Threat_Grid*>(self);
    if(!(grid->Mask&mask)) return Invalid_Position(result);
    const auto left=Truncate((rectangle[0]-grid->OriginX)/grid->CellX);
    const auto firstX=left>0 ? left : 0;
    const auto right=Truncate(((rectangle[0]-grid->OriginX)+rectangle[2])/grid->CellX);
    const auto lastX=right<grid->Width-1 ? right : grid->Width-1;
    const auto bottom=Truncate((grid->OriginY-(rectangle[3]+rectangle[1]))/grid->CellY);
    const auto top=Truncate((grid->OriginY-rectangle[1])/grid->CellY);
    const auto lastY=top<grid->Height-1 ? top : grid->Height-1;
    const auto firstY=bottom>0 ? bottom : 0;
    engine::modes::ThreatQuery query(self,mask,player,1,0.0f,nullptr,nullptr);
    std::int32_t bestX=-1,bestY=-1; float best=-1.0f;
    for(auto y=firstY;y<=lastY;++y) for(auto x=firstX;x<=lastX;++x) {
        const float score=query.Score(x,y);
        if(score>best) { best=score; bestX=x; bestY=y; }
        else if(score==best && leaf_h::Random_Unit()>0.5f) { bestX=x; bestY=y; }
    }
    return bestX!=-1 && bestY!=-1 ? Cell_Position(grid,result,bestX,bestY) : Invalid_Position(result);
}
REIMPL_REPLACE(0x140655400,leaf::Best_Rectangle_Threat_Cell_RT);
}

namespace {
template<class T> struct Range { T* First; T* Last; T* End; };
static_assert(offsetof(Range<void*>,First)==0);
static_assert(offsetof(Range<void*>,Last)==8);
static_assert(offsetof(Range<void*>,End)==0x10);
struct Weighted_Value { void* Type; double Value; std::uint8_t Desired; std::uint8_t Pad[7]; };
static_assert(sizeof(Weighted_Value)==0x18);
static_assert(offsetof(Weighted_Value,Type)==0);
static_assert(offsetof(Weighted_Value,Value)==8);
static_assert(offsetof(Weighted_Value,Desired)==0x10);
struct Category_Weights {
    std::uint32_t Unknown; std::int32_t ObjectIndex; std::uint8_t Pad08[0xc]; std::int32_t Selected;
    std::uint8_t Pad18[8]; Range<std::int32_t> Requirements; std::uint8_t Pad38[0x1c];
    std::uint8_t Disabled; std::uint8_t Pad55[0xb]; Range<void*> Types;
    std::uint32_t* TypeIndices; std::uint8_t Pad80[0x10]; std::uint8_t Desired,Undesired;
    std::uint8_t Pad92[0x1e]; std::uint8_t Primary,Secondary; std::uint8_t PadB2[6];
};
static_assert(sizeof(Category_Weights)==0xb8);
static_assert(offsetof(Category_Weights,ObjectIndex)==4);
static_assert(offsetof(Category_Weights,Selected)==0x14);
static_assert(offsetof(Category_Weights,Requirements)==0x20);
static_assert(offsetof(Category_Weights,Disabled)==0x54);
static_assert(offsetof(Category_Weights,Types)==0x60);
static_assert(offsetof(Category_Weights,TypeIndices)==0x78);
static_assert(offsetof(Category_Weights,Desired)==0x90);
static_assert(offsetof(Category_Weights,Undesired)==0x91);
static_assert(offsetof(Category_Weights,Primary)==0xb0);
static_assert(offsetof(Category_Weights,Secondary)==0xb1);
struct Category_Type { std::uint8_t Pad[0x1648]; std::uint64_t Categories; };
static_assert(offsetof(Category_Type,Categories)==0x1648);
struct Category_Object { std::uint8_t Pad[0x10]; void* Object; };
static_assert(offsetof(Category_Object,Object)==0x10);
struct Requirement_Type { std::uint8_t Pad[0x9c]; std::int32_t Count; float Value; };
static_assert(offsetof(Requirement_Type,Count)==0x9c);
static_assert(offsetof(Requirement_Type,Value)==0xa0);
struct Requirement_Limits { std::uint8_t Pad[0x14]; std::int32_t Count,Override; };
static_assert(offsetof(Requirement_Limits,Count)==0x14);
static_assert(offsetof(Requirement_Limits,Override)==0x18);
struct Requirement { Requirement_Type* Type; Requirement_Limits* Limits; Range<std::int32_t> Members; std::uint8_t Pad28[0x20]; std::int32_t Count; float Value; };
static_assert(sizeof(Requirement)==0x50);
static_assert(offsetof(Requirement,Type)==0);
static_assert(offsetof(Requirement,Limits)==8);
static_assert(offsetof(Requirement,Members)==0x10);
static_assert(offsetof(Requirement,Count)==0x48);
static_assert(offsetof(Requirement,Value)==0x4c);
struct Category_Limits {
    std::uint8_t Pad[0xaa]; std::uint8_t Random; std::uint8_t PadAB; float Delay,ExtraDelay;
    std::uint8_t PadB4[4]; Range<std::uint64_t> Excluded;
};
static_assert(offsetof(Category_Limits,Random)==0xaa);
static_assert(offsetof(Category_Limits,Delay)==0xac);
static_assert(offsetof(Category_Limits,ExtraDelay)==0xb0);
static_assert(offsetof(Category_Limits,Excluded)==0xb8);
struct Category_Policy {
    std::uint8_t Pad[0x40]; float Time; std::uint8_t Pad44[0xc]; Category_Limits* Limits;
    std::uint8_t Pad58[0x78]; Category_Type** Types; std::uint8_t PadD8[0x10]; Requirement* Requirements;
    std::uint8_t PadF0[0xa8]; std::int32_t Unrestricted;
};
static_assert(offsetof(Category_Policy,Time)==0x40);
static_assert(offsetof(Category_Policy,Limits)==0x50);
static_assert(offsetof(Category_Policy,Types)==0xd0);
static_assert(offsetof(Category_Policy,Requirements)==0xe8);
static_assert(offsetof(Category_Policy,Unrestricted)==0x198);
Category_Weights* Category_Table() { return *engine::ai::Selection_Cache_Buffer<Category_Weights*>(engine::ai::Selection_Buffer::GoalRecords); }
bool Global_Flag(engine::ai::Selection_Value value) { return *engine::ai::Selection_Cache_Value<std::uint8_t>(value)!=0; }
bool Blocks_Empty_Category(Category_Weights* weights,Range<Weighted_Value>* values) {
    for(std::uint32_t i=0; i<static_cast<std::uint64_t>(values->Last-values->First); ++i) {
        auto& value=values->First[i];
        if(!value.Type && value.Value>0.0 && (value.Desired ? weights->Desired : weights->Undesired)) return true;
    }
    return false;
}
}
namespace leaf {
float Score_Weighted_Category_RT(void* unused,std::int32_t index,void* raw) {
    auto* policy=static_cast<Category_Policy*>(raw);
    auto* type=policy->Types[index];
    void* object=nullptr;
    const auto objectIndex=Category_Table()[index].ObjectIndex;
    if(objectIndex!=-1) {
        object=(*engine::ai::Selection_Cache_Buffer<Category_Object**>(engine::ai::Selection_Buffer::Candidates))[objectIndex]->Object;
        if(object && Query_Slot2_Then_Forward(object)) type=static_cast<Category_Type*>(Query_Slot2_Then_Forward(object));
    }
    if(policy->Limits->Random)
        return leaf_h::Random_Float_Between(0.0f,Get_Type_Scaled_Value_MC(type)/500.0f);
    auto* weights=&Category_Table()[index];
    if(weights->Disabled) return 0.0f;
    const std::uint8_t force=policy->Unrestricted!=0 || objectIndex!=-1;
    // Home-slot locals occupy eight bytes each in the original frame.
    struct Float_Local { float Value; std::uint32_t Tail; } best{-1.0f,0};
    struct Int_Local { std::int32_t Value; std::uint32_t Tail; } selected{-2,0};
    if(weights->Primary)
        Select_Weighted_Category_RQ(unused,type,weights,engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::PrimaryWeights),engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::PrimaryValues),&best.Value,&selected.Value,object,*engine::ai::Selection_Cache_Value<float>(engine::ai::Selection_Value::Tolerance),force);
    float score=best.Value;
    if(Global_Flag(engine::ai::Selection_Value::Special) && (weights->Secondary || Global_Flag(engine::ai::Selection_Value::PrimaryReady))) {
        Select_Weighted_Category_RQ(unused,type,weights,engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::SecondaryWeights),engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::SecondaryValues),&best.Value,&selected.Value,object,*engine::ai::Selection_Cache_Value<float>(engine::ai::Selection_Value::Tolerance),force);
        score=best.Value;
    }
    Category_Table()[index].Selected=selected.Value;
    if(policy->Unrestricted==0) {
        if(!(score>0.0f)) score=0.0f;
        for(std::uint32_t i=0;i<static_cast<std::uint64_t>(Category_Table()[index].Types.Last-Category_Table()[index].Types.First);++i) {
            auto& current=Category_Table()[index];
            if(void* item=current.Types.First[i]) {
                best.Value=-1.0f;
                Select_Weighted_Effect_MV(unused,policy,item,engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::PrimaryWeights),engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::PrimaryValues),&best.Value,&current.TypeIndices[i],*engine::ai::Selection_Cache_Value<float>(engine::ai::Selection_Value::Tolerance),force);
                score+=best.Value>0.0f ? best.Value : 0.0f; // MAXSS selects zero for unordered.
            }
        }
    }
    // COMISS zero,score; JB includes unordered, so NaN also takes this return.
    if(!(0.0f>=score)) return policy->Unrestricted ? score*2.0f : score; // factor at 0x1408007d4
    const bool primary=Global_Flag(engine::ai::Selection_Value::PrimaryReady),secondary=Global_Flag(engine::ai::Selection_Value::SecondaryReady);
    if((primary && weights->Primary) || (secondary && weights->Secondary)) {
        auto* limits=policy->Limits;
        if(limits->ExtraDelay+limits->Delay>policy->Time) return 0.0f;
        if(primary && weights->Primary && Blocks_Empty_Category(weights,engine::ai::Selection_Cache_Buffer<Range<Weighted_Value>>(engine::ai::Selection_Buffer::PrimaryWeights))) return 0.0f;
        if(Global_Flag(engine::ai::Selection_Value::Special) && secondary && weights->Secondary && Blocks_Empty_Category(weights,engine::ai::Selection_Cache_Buffer<Range<Weighted_Value>>(engine::ai::Selection_Buffer::SecondaryWeights))) return 0.0f;
        const auto count=static_cast<std::uint32_t>(limits->Excluded.Last-limits->Excluded.First);
        for(std::uint32_t i=0;i<count;++i) {
            const auto category=limits->Excluded.First[static_cast<std::int32_t>(i)];
            if(!(category & *engine::ai::Selection_Cache_Value<std::uint64_t>(engine::ai::Selection_Value::CategoryMask)) && (type->Categories & category)) return 0.0f;
        }
        auto* table=Category_Table();
        auto* first=table[index].Requirements.First;
        const auto requirements=static_cast<std::int32_t>(table[index].Requirements.Last-first);
        for(std::int32_t i=0;i<requirements;++i) {
            auto& requirement=policy->Requirements[first[i]];
            if(requirement.Limits->Override==0 && static_cast<std::int32_t>(requirement.Members.Last-requirement.Members.First)<requirement.Limits->Count) return 0.0f;
            if(requirement.Type->Value>requirement.Value) return 0.0f;
            if(requirement.Count<requirement.Type->Count) return 0.0f;
        }
    }
    return 1.0e18f; // .rdata 0x140800804
}
REIMPL_REPLACE(0x14072b940,leaf::Score_Weighted_Category_RT);
}

namespace {
// Three-vector stack slots are 0x10 bytes apart (rsp+40, +50 and +70).
struct Vector_Local { float X,Y,Z; std::uint32_t Tail; float* Data() { return &X; } };
static_assert(sizeof(Vector_Local)==0x10);
static_assert(offsetof(Vector_Local,X)==0);
static_assert(offsetof(Vector_Local,Y)==4);
static_assert(offsetof(Vector_Local,Z)==8);
struct Matrix34 { float M[3][4]; };
static_assert(sizeof(Matrix34)==0x30);
static_assert(offsetof(Matrix34,M)==0);
struct Motion_Parent { std::uint8_t Pad[0x164]; Matrix34 Earlier,Previous; };
static_assert(offsetof(Motion_Parent,Earlier)==0x164);
static_assert(offsetof(Motion_Parent,Previous)==0x194);
struct Motion_Object {
    std::uint8_t Pad[0x78]; float Position[3]; std::uint8_t Pad84[0x24]; Motion_Parent* Parent;
    std::uint8_t PadB0[0x198]; Matrix34 Transform;
};
static_assert(offsetof(Motion_Object,Position)==0x78);
static_assert(offsetof(Motion_Object,Parent)==0xa8);
static_assert(offsetof(Motion_Object,Transform)==0x248);
struct Root_Result { float Value; std::int32_t Status; std::int32_t Iterations; std::uint8_t Tail[0x14]; };
static_assert(sizeof(Root_Result)==0x20); // rbp+20 through the next saved area at +40.
static_assert(offsetof(Root_Result,Value)==0);
static_assert(offsetof(Root_Result,Status)==4);
float Original_Sqrt(float value) { return foundation::Square_Root(value); }
Vector_Local Translation(const Matrix34& m) { return {m.M[0][3],m.M[1][3],m.M[2][3],0}; }
Vector_Local Subtract(Vector_Local a,Vector_Local b) { return {a.X-b.X,a.Y-b.Y,a.Z-b.Z,0}; }
float Length_YXZ(Vector_Local a) { return Original_Sqrt((a.Y*a.Y+a.X*a.X)+a.Z*a.Z); }
float Length_XYZ(Vector_Local a) { return Original_Sqrt((a.X*a.X+a.Y*a.Y)+a.Z*a.Z); }
void Scale(Vector_Local& a,float scale) { a.X*=scale; a.Y*=scale; a.Z*=scale; }
Vector_Local Transform_Point(const Matrix34& m,const float* p) {
    Vector_Local v;
    v.X=((m.M[0][1]*p[1]+m.M[0][0]*p[0])+m.M[0][2]*p[2])+m.M[0][3];
    v.Y=((m.M[1][1]*p[1]+m.M[1][0]*p[0])+m.M[1][2]*p[2])+m.M[1][3];
    v.Z=((m.M[2][1]*p[1]+m.M[2][0]*p[0])+m.M[2][2]*p[2])+m.M[2][3];
    v.Tail=0; return v;
}
}
namespace leaf {
float* Solve_Curved_Motion_Intercept_RT(void* unused,float* result,void* raw,const float* destination,const float* origin,float radius) {
    auto* object=static_cast<Motion_Object*>(raw);
    auto* parent=object->Parent;
    const float timeScale=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    const Vector_Local current=Translation(object->Transform);
    const Vector_Local previous=Translation(parent ? parent->Previous : object->Transform);
    const Vector_Local earlier=Translation(parent ? parent->Earlier : object->Transform);
    auto oldDirection=Subtract(earlier,previous), newDirection=Subtract(current,previous);
    const float oldLength=Length_YXZ(oldDirection);
    if(oldLength>0.0f) Scale(oldDirection,1.0f/oldLength);
    const float newLength=Length_YXZ(newDirection);
    if(newLength>0.0f) Scale(newDirection,1.0f/newLength);
    const float dot=(oldDirection.X*newDirection.X+oldDirection.Y*newDirection.Y)+oldDirection.Z*newDirection.Z;
    const bool parallel=0.001f>dot-1.0f && 0.001f>1.0f-dot;
    const bool bothZero=0.001f>oldLength-0.0f && 0.001f>0.0f-oldLength && 0.001f>newLength-0.0f && 0.001f>0.0f-newLength;
    auto fallback=[&]() {
        Vector_Local from{origin[0],origin[1],origin[2],0};
        Vector_Local to{destination[0],destination[1],destination[2],0};
        Solve_Motion_Intercept_RQ(unused,result,raw,to.Data(),from.Data(),radius);
    };
    if(bothZero || parallel) { fallback(); return result; }
    Vector_Local a=previous,normal=earlier,tangent=current,center;
    if(!Triangle_Circumcenter_RK(a.Data(),normal.Data(),tangent.Data(),center.Data())) { fallback(); return result; }
    auto radial=Subtract(current,center);
    const auto base=Subtract(previous,center);
    normal.X=base.Z*radial.Y-base.Y*radial.Z;
    normal.Y=-(base.Z*radial.X-radial.Z*base.X);
    normal.Z=base.Y*radial.X-radial.Y*base.X;
    tangent.X=normal.Z*radial.Y-normal.Y*radial.Z;
    tangent.Y=-(normal.Z*radial.X-normal.X*radial.Z);
    tangent.Z=normal.Y*radial.X-normal.X*radial.Y;
    const float radialLength=Length_XYZ(radial);
    if(radialLength>0.0f) Scale(radial,1.0f/radialLength);
    if(radialLength==0.0f || normalize_constraint_vector(tangent.Data())==0.0f || normalize_constraint_vector(normal.Data())==0.0f) {
        fallback(); return result;
    }
    Matrix34 frame{{{radial.X,tangent.X,normal.X,center.X},
                    {radial.Y,tangent.Y,normal.Y,center.Y},
                    {radial.Z,tangent.Z,normal.Z,center.Z}}};
    Matrix34 inverse;
    Invert_Uniform_Scale_Transform_BW(&frame,&inverse);
    const auto localOrigin=Transform_Point(inverse,origin);
    leaf::Curved_Intercept_State().Radius=Length_YXZ(Subtract(previous,center));
    if(leaf::Curved_Intercept_State().Radius>1000.0f) { fallback(); return result; }
    const auto travel=Subtract(current,earlier);
    leaf::Curved_Intercept_State().Travel_Per_Second=Length_XYZ(travel)*timeScale;
    leaf::Curved_Intercept_State().Projectile_Per_Second=timeScale*radius;
    leaf::Curved_Intercept_State().Origin_X=localOrigin.X;
    leaf::Curved_Intercept_State().Origin_Y=localOrigin.Y;
    leaf::Curved_Intercept_State().Origin_Z=localOrigin.Z;
    std::uint64_t solver; // Original rbp+100: 8-byte identity-constructor object.
    leaf::Root_Solver_Construct_ACL(&solver);
    Root_Result root;
    leaf::Solve_Secant_Root_ACJ(
        &solver,&root.Value,&leaf::Evaluate_Curved_Intercept_IW,0.1f,1000.0f,0.001f,15);
    if(root.Status) fallback();
    else {
        const float angle=(root.Value * leaf::Curved_Intercept_State().Travel_Per_Second) / leaf::Curved_Intercept_State().Radius;
        std::uint32_t bits; std::memcpy(&bits,&angle,4);
        float sine=angle,cosine=1.0f;
        if((bits&0x7f800000)>0x1d000000) sine=foundation::Sine(angle);
        if((bits&0x7f800000)>0x1d000000) cosine=foundation::Cosine(angle);
        const float distance=leaf::Curved_Intercept_State().Radius;
        sine*=distance; cosine*=distance;
        const float dy=destination[1]-object->Position[1], dz=destination[2]-object->Position[2];
        const float x=((tangent.X*sine+cosine*radial.X)+normal.X*0.0f)+center.X;
        const float y=((tangent.Y*sine+cosine*radial.Y)+normal.Y*0.0f)+center.Y;
        const float z=((tangent.Z*sine+cosine*radial.Z)+normal.Z*0.0f)+center.Z;
        const float dx=destination[0]-object->Position[0];
        result[1]=dy+y; result[0]=x+dx; result[2]=dz+z;
    }
    leaf::Destroy_Root_Solver_ACH(&solver);
    return result;
}
REIMPL_REPLACE(0x140399450,leaf::Solve_Curved_Motion_Intercept_RT);
}
