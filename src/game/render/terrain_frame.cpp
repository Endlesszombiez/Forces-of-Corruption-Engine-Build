#include "terrain_frame.hpp"
#include "terrain_queries.hpp"
#include "terrain_normals.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <immintrin.h>
#include <limits>
#include <stdexcept>
namespace engine::graphics {
namespace {
template<class T>std::size_t Count(const game_stl::Vector<T>& v){auto a=reinterpret_cast<std::uintptr_t>(v.First),b=reinterpret_cast<std::uintptr_t>(v.Last),c=reinterpret_cast<std::uintptr_t>(v.End);if(b<a||c<b||(b-a)%sizeof(T)||(c-a)%sizeof(T)||(!a&&c))throw std::invalid_argument("Invalid spline vector");return (b-a)/sizeof(T);}
template<class T>void Append(game_stl::Vector<T>& v,const T& value){const auto n=Count(v);if(v.Last==v.End){const auto cap=std::max(n+1,n+n/2);if(cap>std::numeric_limits<std::size_t>::max()/sizeof(T))throw std::length_error("Spline vector too large");auto* p=static_cast<T*>(game_stl::Allocate_Bytes(cap*sizeof(T)));if(n)std::memcpy(p,v.First,n*sizeof(T));game_stl::Free_Storage(&v);v={p,p+n,p+cap};}*v.Last++=value;}
template<class T>void Clone(const game_stl::Vector<T>& from,game_stl::Vector<T>& to){const auto n=Count(from);if(!n)return;auto* p=static_cast<T*>(game_stl::Allocate_Bytes(n*sizeof(T)));std::memcpy(p,from.First,n*sizeof(T));to={p,p+n,p+n};}
template<class T>void Erase_First(game_stl::Vector<T>& v){const auto n=Count(v);if(!n)throw std::invalid_argument("Missing spline timing row");if(n>1)std::memmove(v.First,v.First+1,(n-1)*sizeof(T));--v.Last;}
Spline_Lifetime_State& State(void* p){if(!p)throw std::invalid_argument("Missing spline lifetime");return *static_cast<Spline_Lifetime_State*>(p);}
void Corner_Index(const Spline_Lifetime_State& s,int i){if(i<1||std::size_t(i)+1>=Count(s.Points))throw std::out_of_range("Spline corner index");}
struct Working {
 Spline_Lifetime_State Value;
 explicit Working(const Spline_Lifetime_State& s):Value(s){Value.Points={};Value.Values={};Value.Times={};Value.Flags={};Value.Positions={};Value.Normals={};try{Clone(s.Points,Value.Points);Clone(s.Values,Value.Values);Clone(s.Times,Value.Times);Clone(s.Flags,Value.Flags);Clone(s.Positions,Value.Positions);Clone(s.Normals,Value.Normals);}catch(...){Clear();throw;}}
 void Clear()noexcept{game_stl::Free_Storage(&Value.Points);game_stl::Free_Storage(&Value.Values);game_stl::Free_Storage(&Value.Times);game_stl::Free_Storage(&Value.Flags);game_stl::Free_Storage(&Value.Positions);game_stl::Free_Storage(&Value.Normals);}
 ~Working(){Clear();}
 void Publish(Spline_Lifetime_State& s){std::swap(s.Points,Value.Points);std::swap(s.Values,Value.Values);std::swap(s.Times,Value.Times);std::swap(s.Flags,Value.Flags);std::swap(s.Positions,Value.Positions);std::swap(s.Normals,Value.Normals);s.Time=Value.Time;s.Current=Value.Current;std::memcpy(s.Center,Value.Center,24);}
};
void Rebuild_Inplace(Spline_Lifetime_State& s){s.Positions.Last=s.Positions.First;s.Normals.Last=s.Normals.First;const auto n=Count(s.Points);if(n>2){if(Count(s.Flags)<n)throw std::invalid_argument("Missing spline corner flags");Append_Spline_Path_Edge(&s,0);for(std::size_t i=1;i+1<n;++i)Emit_Spline_Path_Corner(&s,int(i));Append_Spline_Path_Edge(&s,int(n)-2);Update_Spline_Path_Bounds(&s);}}
}
void Read_Terrain_Model_Scale_Rotation(const void* p,void* scale,void* rotation){if(!p&&(scale||rotation))throw std::invalid_argument("Missing terrain model transform");auto* b=static_cast<const std::byte*>(p);if(scale)std::memcpy(scale,b+0x108,4);if(rotation)std::memcpy(rotation,b+0x10c,12);}
void Read_Terrain_Model_Translation(const void* p,void* translation){if(!translation)return;if(!p)throw std::invalid_argument("Missing terrain model translation");std::memcpy(translation,static_cast<const std::byte*>(p)+0x118,12);}
void Append_Spline_Path_Edge(void* self,std::int32_t index) {
    auto* s=&State(self);if(index<0||std::size_t(index)+1>=Count(s->Points))throw std::out_of_range("Spline edge index");auto& a=s->Points.First[index];auto& b=s->Points.First[index+1];float dy=a.Y-b.Y;
    float slope,inv;if(dy==0.0f || std::isnan(dy)) {slope=1.0f;inv=0.0f;}else {slope=(b.X-a.X)/dy;inv=1.0f;float root=std::sqrt(slope*slope+1.0f);if(root>0.0f) {inv=1.0f/root;slope=inv*slope;}}
    float oy=s->Width*slope,ox=s->Width*inv;a.OffsetZ=0;a.OffsetY=oy;a.OffsetX=ox;
    float cy=oy+b.Y;float cross=((b.Y-cy)*a.X-(a.Y-cy)*b.X)+(ox+b.X)*dy;if(cross>0) {ox=-ox;oy=-oy;}
    auto anchor=index==0?0:static_cast<std::int32_t>(s->Points.size())-1;float x=s->Points.First[anchor].X,y=s->Points.First[anchor].Y;
    Spline_Path_Vector positive{x+ox,y+oy,0},negative{x-ox,y-oy,0};
    positive.Z=Terrain_Height(s->Terrain,positive.X,positive.Y)+0.1f;negative.Z=Terrain_Height(s->Terrain,negative.X,negative.Y)+0.1f; // 0x1408007b4

    Append(s->Positions,positive);Append(s->Positions,negative);s->Points.First[anchor].Segment_Count=1;
    Spline_Path_Vector normal{};Sample_Terrain_Surface(s->Terrain,positive.X,positive.Y,nullptr,&normal.X);Append(s->Normals,normal);
    Sample_Terrain_Surface(s->Terrain,negative.X,negative.Y,nullptr,&normal.X);Append(s->Normals,normal);
}
void Emit_Spline_Path_Corner(void* self,std::int32_t index) {
    auto* p=&State(self);Corner_Index(*p,index);auto* pts=p->Points.First;auto& a=pts[index-1];auto& b=pts[index];auto& c=pts[index+1];
    float dx=b.X-a.X,dy=b.Y-a.Y;float ex=b.X-c.X,ey=b.Y-c.Y;float length=std::sqrt(dy*dy+dx*dx);
    if(length>0) { float r=1.0f/length;dy=r*dy;dx=r*dx; }
    length=std::sqrt(ey*ey+ex*ex);if(length>0) { float r=1.0f/length;ey=r*ey;ex=r*ex; }
    float y=dy-ey,x=dx-ex;float scale=(2.0f/std::sqrt(y*y+x*x))*p->Width;
    float simple[3],corner[3];
    if(y==0||std::isnan(y)) {simple[0]=0;simple[1]=1;}else {simple[0]=1;simple[1]=(ex-dx)/y;length=std::sqrt(simple[1]*simple[1]+1.0f);if(length>0){simple[0]=1.0f/length;simple[1]=simple[0]*simple[1];}}
    simple[2]=0;simple[0]*=scale;simple[1]*=scale;
    corner[0]=1;if(x==0||std::isnan(x)){corner[0]=0;corner[1]=1;}else{corner[1]=y/x;length=std::sqrt(corner[1]*corner[1]+1.0f);if(length>0){corner[0]=1.0f/length;corner[1]=corner[0]*corner[1];}}
    corner[0]*=p->Width;corner[2]=0;corner[1]*=p->Width;
    const float signed_area=((b.Y-(simple[1]+b.Y))*a.X-(a.Y-(simple[1]+b.Y))*b.X)+(simple[0]+b.X)*(a.Y-b.Y);
    if(signed_area>0){simple[0]=-simple[0];simple[1]=-simple[1];}
    Emit_Spline_Path_Join(self,index,simple,corner);
}
void Emit_Spline_Path_Join(void* self,std::int32_t index,float* simple,float* corner) {
    auto* p=&State(self);Corner_Index(*p,index);auto* points=p->Points.First;
    float ax=points[index].X-points[index-1].X,ay=points[index].Y-points[index-1].Y,az=points[index].Z-points[index-1].Z;
    float bx=points[index].X-points[index+1].X,by=points[index].Y-points[index+1].Y,bz=points[index].Z-points[index+1].Z;
    float length=_mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss((ay*ay+ax*ax)+az*az)));
    if(length>0) { const float reciprocal=1.0f/length; ax=reciprocal*ax; ay=reciprocal*ay; az=reciprocal*az; }
    length=_mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss((by*by+bx*bx)+bz*bz)));
    if(length>0) { const float reciprocal=1.0f/length; bz=bz*reciprocal; bx=reciprocal*bx; by=reciprocal*by; }
    const float angle=std::acos((ay*by+bx*ax)+az*bz);
    if(angle*57.2957763671875f>90.0f) {
        points[index].Kind=0; const float x=p->Points.First[index].X,y=p->Points.First[index].Y;
        const float plus_x=simple[0]+x,plus_y=simple[1]+y,minus_x=x-simple[0],minus_y=y-simple[1];
        Terrain_Height(p->Terrain,plus_x,plus_y); Terrain_Height(p->Terrain,minus_x,minus_y);
        auto position=p->Points.First[index]; Spline_Path_Vector value{position.X+simple[0],position.Y+simple[1],position.Z+simple[2]}; Append(p->Positions,value);
        position=p->Points.First[index]; value={position.X-simple[0],position.Y-simple[1],position.Z-simple[2]}; Append(p->Positions,value);
        p->Points.First[index].Segment_Count=1; Spline_Path_Vector plus_normal,minus_normal;
        Sample_Terrain_Surface(p->Terrain,plus_x,plus_y,nullptr,&plus_normal.X); Sample_Terrain_Surface(p->Terrain,minus_x,minus_y,nullptr,&minus_normal.X);
        Append(p->Normals,plus_normal); Append(p->Normals,minus_normal);
    } else {
        if(Count(p->Flags)<=std::size_t(index))throw std::invalid_argument("Missing spline corner flag");points[index].Kind=2; points=p->Points.First;
        const float y=points[index].Y,previous_y=points[index-1].Y;
        const float next_y=corner[1]+y;
        if(((y-next_y)*points[index-1].X-(previous_y-next_y)*points[index].X)+(corner[0]+points[index].X)*(previous_y-y)>0) { corner[0]=-corner[0]; corner[1]=-corner[1]; corner[2]=-corner[2]; }
        points[index].OffsetX=corner[0];points[index].OffsetY=corner[1];points[index].OffsetZ=corner[2]; const float x=points[index].X,center_y=points[index].Y;
        const float plus_x=x+corner[0],minus_x=x-corner[0],plus_y=center_y+corner[1],minus_y=center_y-corner[1];
        Spline_Path_Vector plus{plus_x,plus_y,Terrain_Height(p->Terrain,plus_x,plus_y)+0.1f};
        Spline_Path_Vector minus{minus_x,minus_y,Terrain_Height(p->Terrain,minus_x,minus_y)+0.1f};
        Append(p->Positions,plus); Append(p->Positions,minus); Append(p->Positions,minus); Append(p->Positions,plus);
        p->Flags.First[index]=1; p->Points.First[index].Segment_Count=2; Spline_Path_Vector plus_normal,minus_normal;
        Sample_Terrain_Surface(p->Terrain,plus_x,plus_y,nullptr,&plus_normal.X); Sample_Terrain_Surface(p->Terrain,minus_x,minus_y,nullptr,&minus_normal.X);
        Append(p->Normals,plus_normal); Append(p->Normals,minus_normal); Append(p->Normals,minus_normal); Append(p->Normals,plus_normal);
    }
}
namespace {float Max_Frame(float a,float b){return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a),_mm_set_ss(b)));}float Min_Frame(float a,float b){return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a),_mm_set_ss(b)));}}
void Update_Spline_Path_Bounds(void* self) {
    auto* owner = &State(self);
    const std::int32_t count = static_cast<std::int32_t>(Count(owner->Points));
    if (count < 3) return;
    float maximum[3], minimum[3];
    for (std::size_t axis = 0; axis < 3; ++axis)
        maximum[axis] = minimum[axis] = (&owner->Points.First[0].X)[axis];
    std::int64_t index = 1;
    if (count >= 5) {
        const std::int64_t groups = (static_cast<std::int64_t>(count) - 5) / 4 + 1;
        for (std::int64_t group = 0; group < groups; ++group) {
            for (std::size_t axis = 0; axis < 3; ++axis) {
                const float first = (&owner->Points.First[static_cast<std::size_t>(index)].X)[axis];
                maximum[axis] = Max_Frame(first, maximum[axis]);
                minimum[axis] = Min_Frame(first, minimum[axis]);
                for (std::int64_t step = 1; step < 4; ++step) {
                    const float next = (&owner->Points.First[static_cast<std::size_t>(index + step)].X)[axis];
                    maximum[axis] = Max_Frame(maximum[axis], next);
                    minimum[axis] = Min_Frame(minimum[axis], next);
                }
            }
            index += 4;
        }
    }
    for (; index < count; ++index) {
        for (std::size_t axis = 0; axis < 3; ++axis) {
            const float next = (&owner->Points.First[static_cast<std::size_t>(index)].X)[axis];
            maximum[axis] = Max_Frame(next, maximum[axis]);
            minimum[axis] = Min_Frame(next, minimum[axis]);
        }
    }
    owner->Center[0] = (maximum[0] + minimum[0]) * 0.5f;
    owner->Extent[0] = std::abs(minimum[0] - maximum[0]);
    owner->Center[1] = (maximum[1] + minimum[1]) * 0.5f;
    owner->Extent[1] = std::abs(minimum[1] - maximum[1]);
    owner->Extent[0] = owner->Extent[0] * 0.5f;
    owner->Center[2] = (maximum[2] + minimum[2]) * 0.5f;
    owner->Extent[2] = std::abs(minimum[2] - maximum[2]);
    owner->Extent[2] = owner->Extent[2] * 0.5f;
    owner->Extent[1] = owner->Extent[1] * 0.5f;
}
// The original rebuild resets positions and appends normals. Keep that layout
// behavior; stage storage so failure cannot publish half a path.
void Rebuild_Spline_Path(void* object){auto& s=State(object);Working work(s);Rebuild_Inplace(work.Value);work.Publish(s);}
void Advance_Spline_Lifetime(void* object,float elapsed){auto& s=State(object);const float step=elapsed*s.Speed,next=step+s.Time;const auto count=Count(s.Times);if(!count||!(next-*s.Times.First>s.Lifetime)){s.Time=next;return;}if(Count(s.Points)!=count||Count(s.Values)!=count||Count(s.Flags)!=count)throw std::invalid_argument("Mismatched spline timing rows");Working work(s);auto& v=work.Value;v.Time=next;while(Count(v.Times)&&v.Time-*v.Times.First>v.Lifetime){const auto n=Count(v.Points);v.Current=0;if(n==1&&v.Points.First->Segment_Count>0){const auto remove=std::size_t(v.Points.First->Segment_Count)*2;const auto positions=Count(v.Positions);if(positions&&remove>positions)throw std::invalid_argument("Spline position underflow");// A prior rebuild with fewer than three points already clears geometry.
if(positions)v.Positions.Last-=remove;v.Normals.Last=v.Normals.First;}Erase_First(v.Points);Erase_First(v.Values);Erase_First(v.Times);Erase_First(v.Flags);if(n!=1){--v.Current;Rebuild_Inplace(v);}v.Current=-1;}work.Publish(s);}
std::uintptr_t Update_Terrain_Renderer_Frame(void* object,float elapsed){if(!object)throw std::invalid_argument("Missing terrain renderer");auto* bytes=static_cast<std::byte*>(object);auto* model=*reinterpret_cast<std::byte**>(bytes+8);if(!model)throw std::invalid_argument("Missing terrain model");float scale,translation[3];Read_Terrain_Model_Scale_Rotation(model,&scale,nullptr);Read_Terrain_Model_Translation(model,translation);float matrix[]={scale,0,0,translation[0],0,scale,0,translation[1],0,0,scale,translation[2]},inverse[12];leaf::Invert_Affine_Matrix_RC(matrix,inverse);std::memcpy(bytes+0xd8,inverse,32);
 struct Node{void* Previous;Node* Next;void* List;void* Member;};const auto count=*reinterpret_cast<std::uint32_t*>(model+0x1e8);auto& index=*reinterpret_cast<std::int32_t*>(model+0x1f0);auto& cursor=*reinterpret_cast<Node**>(model+0x1f8);auto* head=*reinterpret_cast<Node**>(model+0x1c8);std::uintptr_t result=reinterpret_cast<std::uintptr_t>(model);for(std::uint32_t i=0;i<count;++i){if(i==std::uint32_t(index)+1u){index=std::int32_t(i);if(!cursor)throw std::invalid_argument("Missing spline cursor");cursor=cursor->Next;}else if(std::int32_t(i)!=index){cursor=head;index=0;for(std::uint32_t j=0;j<i;++j){if(!cursor)throw std::invalid_argument("Broken spline list");cursor=cursor->Next;++index;}}if(!cursor||!cursor->Member)throw std::invalid_argument("Missing spline member");auto* spline=static_cast<std::byte*>(cursor->Member)-0x10;Advance_Spline_Lifetime(spline,elapsed);result=Count(State(spline).Times);}return result;}
}
