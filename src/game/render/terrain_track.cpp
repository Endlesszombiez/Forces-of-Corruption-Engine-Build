#include "terrain_track.hpp"
#include "terrain_spline.hpp"
#include "terrain_source.hpp"
#include "terrain_material.hpp"
#include "texture_cache.hpp"
#include "texture.hpp"
#include "terrain_queries.hpp"
#include "terrain_normals.hpp"
#include "mesh_collision.hpp"
#include "transform_state.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/net/packet_pool.hpp"
#include <Windows.h>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <vector>
namespace engine::graphics {
namespace {
bool Frozen(){return GetCurrentThreadId()==*threading::Main_Id_Field<DWORD>()&&*Render_Pass_Active_Field<std::uint8_t>();}
template<class T>using Values=std::vector<T,foundation::Allocator<T>>;
template<class T>void Store(game_stl::Vector<T>& to,const T* p,std::size_t n){
 game_stl::Vector<T> next{};if(n){auto* memory=static_cast<T*>(game_stl::Allocate_Bytes(n*sizeof(T)));std::memcpy(memory,p,n*sizeof(T));next={memory,memory+n,memory+n};}std::swap(to,next);if(next.First)game_stl::Free_Storage(&next);
}
template<class T>void Copy(game_stl::Vector<T>& to,const game_stl::Vector<T>& from){Store(to,from.First,from.size());}
void Name(game_stl::String& to,const char* p,std::size_t n){if(n<16){game_stl::Tidy(&to);std::memcpy(to.Buffer,p,n);to.Buffer[n]=0;to.Size=n;return;}auto* memory=static_cast<char*>(game_stl::Allocate_Bytes(n+1));std::memcpy(memory,p,n);memory[n]=0;game_stl::Tidy(&to);to.Pointer=memory;to.Size=to.Capacity=n;}
void Free_Geometry(Terrain_Spline& s){game_stl::Vector<Lit_Decal_Vertex> vertices{s.Vertices,s.Vertices?s.Vertices+s.Vertex_Count:nullptr,s.Vertices?s.Vertices+s.Vertex_Count:nullptr};game_stl::Vector<std::uint16_t> indices{s.Indices,s.Indices?s.Indices+s.Index_Count:nullptr,s.Indices?s.Indices+s.Index_Count:nullptr};if(vertices.First)game_stl::Free_Storage(&vertices);if(indices.First)game_stl::Free_Storage(&indices);s.Vertices=nullptr;s.Indices=nullptr;s.Vertex_Count=s.Index_Count=0;}
void Free_Owned(Terrain_Spline& s){if(s.Texture)s.Texture->Release();s.Texture=nullptr;game_stl::Tidy(&s.Texture_Name);for(auto* v:{&s.Control_Widths,&s.Widths,&s.Alphas})if(v->First)game_stl::Free_Storage(v);Free_Geometry(s);Clear_Mesh_Collision_Data(&s.Collision);}
void Scalars(Terrain_Spline& to,const Terrain_Spline& from){
 to.Lifetime=from.Lifetime;to.Selected=from.Selected;to.Terrain=from.Terrain;to.Start=from.Start;to.Flags=from.Flags;to.Height_Offset=from.Height_Offset;to.Spacing=from.Spacing;to.Height_Mode=from.Height_Mode;to.Default_Width=from.Default_Width;to.Texture_Length=from.Texture_Length;to.U_Speed=from.U_Speed;to.V_Speed=from.V_Speed;std::memcpy(to.Matrix,from.Matrix,sizeof to.Matrix);to.Opacity=from.Opacity;to.First_Alpha=from.First_Alpha;to.Last_Alpha=from.Last_Alpha;to.Sampler_U=from.Sampler_U;to.Sampler_V=from.Sampler_V;
}
void Clone(Terrain_Spline& to,const Terrain_Spline& from){Scalars(to,from);Copy(to.Curve.Points,from.Curve.Points);Copy(to.Control_Widths,from.Control_Widths);Copy(to.Alphas,from.Alphas);Name(to.Texture_Name,from.Texture_Name.c_str(),from.Texture_Name.Size);to.Set_Texture(from.Texture);}
void Publish(Terrain_Spline& to,Terrain_Spline& from){
 // Swap complete owned payloads; preserve both refcount bases and membership.
 std::swap(to.Curve.Points,from.Curve.Points);for(int a=0;a<3;++a)std::swap(to.Curve.Coefficients[a],from.Curve.Coefficients[a]);std::swap(to.Curve.Lengths,from.Curve.Lengths);std::swap(to.Curve.Length,from.Curve.Length);std::swap(to.Curve.Samples,from.Curve.Samples);std::swap(to.Curve.Intervals,from.Curve.Intervals);
 // All fields after the embedded curve are trivial representations. The staged
 // owner receives every old allocation and releases it on scope exit.
 auto* a=reinterpret_cast<std::byte*>(&to)+0xe8;auto* b=reinterpret_cast<std::byte*>(&from)+0xe8;for(std::size_t i=0;i<sizeof(Terrain_Spline)-0xe8;++i)std::swap(a[i],b[i]);
}
void Mesh(Terrain_Spline& s){
 if(s.Curve.Points.size()<3||!s.Terrain)return;const auto rows=s.Curve.Samples.size(),cols=s.Alphas.size();if(cols<2||s.Widths.size()!=rows||!rows)throw std::invalid_argument("Missing track width or opacity samples");
 if(rows>65535/cols)throw std::length_error("Terrain track exceeds16-bit vertices");
 Values<Lit_Decal_Vertex> vertices;Values<std::uint16_t> indices;Values<Mesh_Point> points;Values<Mesh_Triangle> triangles;vertices.reserve(rows*cols);points.reserve(rows*cols);indices.reserve((rows-1)*(cols-1)*6);triangles.reserve((rows-1)*(cols-1)*2);
 if(!std::isfinite(s.First_Alpha)||!std::isfinite(s.Last_Alpha)||s.First_Alpha<0||s.First_Alpha>1||s.Last_Alpha<0||s.Last_Alpha>1)throw std::invalid_argument("Invalid track endpoint opacity");
 const float total=s.Curve.Length,step=1.f/float(cols-1);const float base=s.Texture_Length==0||std::isnan(s.Texture_Length)?1.f:total/s.Texture_Length;
 for(std::size_t row=0;row<rows;++row){const auto& sample=s.Curve.Samples.First[row];const auto& p=sample.Position;const float tx=sample.Tangent.X,ty=sample.Tangent.Y;const double size=std::hypot(double(tx),double(ty));
 // A stationary XY tangent uses the neighboring sampled chord. Fully coincident
 // points use +Y as the strip direction, producing a finite zero-length mesh.
 float nx,ny;if(size>0){nx=float(ty/size);ny=float(-tx/size);}else{const auto& a=s.Curve.Samples.First[row?row-1:row].Position;const auto& b=s.Curve.Samples.First[row+1<rows?row+1:row].Position;const auto span=std::hypot(double(b.X-a.X),double(b.Y-a.Y));nx=span?float((b.Y-a.Y)/span):1;ny=span?float((a.X-b.X)/span):0;}
 const float half=s.Widths.First[row]*.5f,dx=nx*(half+half)*step,dy=ny*(half+half)*step;float x=p.X+nx*half,y=p.Y+ny*half;
 float position[3]{},normal[3]{0,0,1};float z=0;if(s.Height_Mode==0)z=static_cast<const Terrain_Query_Data*>(s.Terrain)->Water_Height+1;else if(s.Height_Mode==1||s.Height_Mode==2){Sample_Terrain_Surface(s.Terrain,s.Height_Mode==2?p.X:x,s.Height_Mode==2?p.Y:y,position,normal);z=position[2]+(s.Height_Mode==2?s.Height_Offset:0);}
 const float u=total?sample.Distance*base/total:0;float v=0;
 for(std::size_t col=0;col<cols;++col){float opacity=s.Alphas.First[col]*s.Opacity*255;if(!std::isfinite(opacity)||opacity<0||opacity>255)throw std::invalid_argument("Track opacity outside byte range");unsigned alpha=unsigned(opacity);if(row==0)alpha=unsigned(float(alpha&255)*s.First_Alpha);if(row+1==rows)alpha=unsigned(float(alpha&255)*s.Last_Alpha);
 Lit_Decal_Vertex vertex{{x,y,z},{normal[0],normal[1],normal[2]},(alpha<<24)|0xffffff,{u,v}};vertices.push_back(vertex);points.push_back({x,y,z});
 if(row+1<rows&&col+1<cols){const auto i=std::uint32_t(row*cols+col),next=i+1,below=i+std::uint32_t(cols),diagonal=below+1;auto emit=[&](unsigned a,unsigned b,unsigned c){indices.push_back(std::uint16_t(a));indices.push_back(std::uint16_t(b));indices.push_back(std::uint16_t(c));triangles.push_back({{a,b,c}});};if(col&1){emit(i,next,below);emit(below,diagonal,next);}else{emit(i,next,diagonal);emit(diagonal,below,i);}}
 x-=dx;y-=dy;v+=step;
 }
 }
 // Collision construction publishes only after its own complete build succeeds.
 Build_Mesh_Collision(s.Collision,{points.data(),points.size()},{triangles.data(),triangles.size()});game_stl::Vector<Lit_Decal_Vertex> out{};game_stl::Vector<std::uint16_t> ids{};try{Store(out,vertices.data(),vertices.size());Store(ids,indices.data(),indices.size());}catch(...){if(out.First)game_stl::Free_Storage(&out);throw;}Free_Geometry(s);s.Vertices=out.First;s.Indices=ids.First;s.Vertex_Count=unsigned(out.size());s.Index_Count=unsigned(ids.size());
}
void Sample(Terrain_Spline& s){
 if(s.Curve.Points.size()<3)return;if(s.Control_Widths.size()!=s.Curve.Points.size())throw std::invalid_argument("Track width/control count mismatch");for(auto* p=s.Control_Widths.First;p!=s.Control_Widths.Last;++p)if(!std::isfinite(*p)||*p<0)throw std::invalid_argument("Invalid track width");
 Sample_Cubic_Spline(s.Curve,s.Spacing,true);Values<float> widths;widths.reserve(s.Curve.Samples.size());for(std::size_t i=0;i<s.Curve.Intervals.size();++i){const auto steps=s.Curve.Intervals.First[i];const float from=s.Control_Widths.First[i],delta=s.Control_Widths.First[i+1]-from,reciprocal=1.f/float(steps);for(unsigned j=0;j<steps;++j)widths.push_back((float(j)*reciprocal)*delta+from);}widths.push_back(s.Control_Widths.Last[-1]);Store(s.Widths,widths.data(),widths.size());Mesh(s);
}
struct Cursor {int Old=Current_Cubic_Spline_Segment();bool Commit=false;~Cursor(){if(!Commit)Current_Cubic_Spline_Segment()=Old;}};
bool End(const ChunkReaderClass& r){return r.Depth>0?r.Counters[r.Depth-1]==int(r.Headers[r.Depth-1].Size&0x7fffffffu):r.File&&r.File->Tell()==r.File->Size();}
struct Close{ChunkReaderClass& Reader;bool Active=true;~Close(){if(Active)Reader.Close_Chunk();}bool Finish(){Active=false;return Reader.Close_Chunk();}};
template<class T>void Append(game_stl::Vector<T>& to,const T& value){Values<T> items;if(to.First)items.assign(to.First,to.Last);items.push_back(value);Store(to,items.data(),items.size());}
bool Read(Terrain_Spline& s,ChunkReaderClass& r){
 if(!r.Open_Chunk())return false;Close outer{r};if(r.Cur_Chunk_Id()!=0x100)return false;bool found=false;
 while(!End(r)){if(!r.Open_Chunk())return false;Close child{r};auto id=r.Cur_Chunk_Id();
 if(id==0x101||id==0x102||id==0x104||id==0x105){while(!End(r)){if(!r.Open_Micro_Chunk())return false;const auto tag=r.Cur_Micro_Chunk_Id();void* target=nullptr;int bytes=4;std::uint32_t unused=0;
 if(id==0x101){switch(tag){case 0:target=&s.Lifetime;break;case 1:target=&s.Flags;break;case 2:target=&s.Spacing;break;case 3:target=&s.U_Speed;break;case 4:target=&s.V_Speed;break;case 5:target=&s.Opacity;break;case 6:target=&unused;break;case 10:target=&s.First_Alpha;break;case 11:target=&s.Last_Alpha;break;case 12:target=&s.Height_Offset;break;case 13:target=&s.Texture_Length;break;case 14:target=&s.Sampler_U;bytes=1;break;case 15:target=&s.Sampler_V;bytes=1;break;case 16:target=&s.Height_Mode;break;default:break;}}
 if(target&&!r.Read(target,bytes,nullptr))return false;
 if(id==0x102&&tag==7){Cubic_Point p;if(!r.Read(&p,12,nullptr))return false;Append(s.Curve.Points,p);}
 if((id==0x104&&tag==8)||(id==0x105&&tag==9)){float value;if(!r.Read(&value,4,nullptr))return false;Append(id==0x104?s.Control_Widths:s.Alphas,value);}
 if(!r.Close_Micro_Chunk())return false;}found=true;
 }else if(id==0x103){std::string text;if(!r.Read_String(&text,nullptr))return false;Name(s.Texture_Name,text.data(),text.size());s.Set_Texture(Terrain_Material_Textures().Find_Load(text.c_str(),true,true,0));found=true;}
 if(!child.Finish())return false;
 }return outer.Finish()&&found;
}
}
Terrain_Spline::Terrain_Spline(){game_stl::Construct_Empty(&Texture_Name);Initialize_Mesh_Collision_Data(&Collision);Matrix[0]=Matrix[5]=Matrix[10]=1;try{Default_Terrain_Track(*this);}catch(...){Free_Owned(*this);throw;}}
Terrain_Spline::~Terrain_Spline(){Free_Owned(*this);}
void* Construct_Terrain_Track(void* p){return ::new(p)Terrain_Spline;}
void Destroy_Terrain_Track(void* p){static_cast<Terrain_Spline*>(p)->~Terrain_Spline();}
void* Delete_Terrain_Track(void* p,std::uint32_t flags){Destroy_Terrain_Track(p);if(flags&1)foundation::Deallocate(p);return p;}
void* Delete_Terrain_Track_Secondary(void* p,std::uint32_t flags){return Delete_Terrain_Track(static_cast<std::byte*>(p)-0x10,flags);}
void Default_Terrain_Track(Terrain_Spline& s){if(Frozen())return;const float ones[]={1,1,1};Values<float> alphas;if(s.Alphas.First)alphas.assign(s.Alphas.First,s.Alphas.Last);alphas.insert(alphas.end(),ones,ones+3);Store(s.Alphas,alphas.data(),alphas.size());Name(s.Texture_Name,"W_Generic_White.tga",19);s.Set_Texture(Terrain_Material_Textures().Find_Load(s.Texture_Name.c_str(),true,true,0));s.Lifetime=10;s.Spacing=50;s.Selected=-1;s.Default_Width=20;s.Opacity=1;s.Flags=7;s.Height_Mode=1;s.First_Alpha=s.Last_Alpha=s.Height_Offset=s.Texture_Length=0;s.Sampler_U=s.Sampler_V=0;}
void Reset_Terrain_Track(Terrain_Spline& s){if(Frozen())return;s.Curve.Points.Last=s.Curve.Points.First;for(auto& c:s.Curve.Coefficients)c.Last=c.First;s.Curve.Lengths.Last=s.Curve.Lengths.First;s.Curve.Samples.Last=s.Curve.Samples.First;s.Curve.Intervals.Last=s.Curve.Intervals.First;s.Curve.Length=0;s.Control_Widths.Last=s.Control_Widths.First;s.Widths.Last=s.Widths.First;s.Alphas.Last=s.Alphas.First;s.Selected=-1;s.Set_Texture(nullptr);s.Texture_Name.Size=0;if(s.Texture_Name.Capacity>=16)s.Texture_Name.Pointer[0]=0;else s.Texture_Name.Buffer[0]=0;std::memset(s.Matrix,0,sizeof s.Matrix);s.Matrix[0]=s.Matrix[5]=s.Matrix[10]=1;s.U_Speed=s.V_Speed=s.Start=0;s.Terrain=nullptr;Free_Geometry(s);Clear_Mesh_Collision_Data(&s.Collision);Initialize_Mesh_Collision_Data(&s.Collision);s.Narrow_Start=s.Wide_Start=s.Index_Start=0;s.Narrow_Buffer=s.Wide_Buffer=s.Index_Buffer=0;s.Narrow_Count=s.Wide_Count=s.Element_Count=0;}
namespace {
bool Selected(const Terrain_Spline& s){return s.Selected>=0&&std::size_t(s.Selected)<s.Curve.Points.size()&&std::size_t(s.Selected)<s.Control_Widths.size();}
void Check_Point(const Cubic_Point& p){if(!std::isfinite(p.X)||!std::isfinite(p.Y)||!std::isfinite(p.Z))throw std::invalid_argument("Nonfinite track control");}
void Check_Width(float width){if(!std::isfinite(width)||width<0)throw std::invalid_argument("Invalid track control width");}
template<class T>void Erase(game_stl::Vector<T>& v,std::size_t i){std::memmove(v.First+i,v.First+i+1,(v.size()-i-1)*sizeof(T));--v.Last;}
template<class Change>void Edit(Terrain_Spline& s,Change change){Cursor cursor;Terrain_Spline next;Clone(next,s);change(next);Sample(next);Publish(s,next);cursor.Commit=true;}
}
void Append_Terrain_Track_Point(Terrain_Spline& s,const Cubic_Point& point){
 if(Frozen())return;Check_Point(point);Check_Width(s.Default_Width);if(s.Control_Widths.size()!=s.Curve.Points.size())throw std::invalid_argument("Track width/control count mismatch");
 // Copy first:the caller may pass an existing control in this same owner.
 const Cubic_Point copy=point;Edit(s,[&](Terrain_Spline& next){Append(next.Curve.Points,copy);Append(next.Control_Widths,next.Default_Width);});
}
bool Remove_Selected_Terrain_Track_Point(Terrain_Spline& s){
 if(Frozen()||!Selected(s))return false;const auto i=std::size_t(s.Selected);
 Edit(s,[&](Terrain_Spline& next){Erase(next.Curve.Points,i);Erase(next.Control_Widths,i);--next.Selected;});return true;
}
bool Set_Selected_Terrain_Track_Point(Terrain_Spline& s,const Cubic_Point& point){
 if(Frozen()||!Selected(s))return false;Check_Point(point);const Cubic_Point copy=point;
 Edit(s,[&](Terrain_Spline& next){next.Curve.Points.First[next.Selected]=copy;});return true;
}
bool Set_Selected_Terrain_Track_Width(Terrain_Spline& s,float width){
 if(Frozen()||!Selected(s))return false;Check_Width(width);
 Edit(s,[&](Terrain_Spline& next){next.Control_Widths.First[next.Selected]=width;});return true;
}
void Advance_Terrain_Track_Widths(Terrain_Spline& s,float delta){
 if(Frozen())return;if(!std::isfinite(delta))throw std::invalid_argument("Nonfinite track width increment");
 if(s.Control_Widths.size()!=s.Curve.Points.size())throw std::invalid_argument("Track width/control count mismatch");
 Edit(s,[&](Terrain_Spline& next){
  const auto count=next.Control_Widths.size(),packed=count-count%16;std::size_t i=0;
  // Match original packed-prefix and scalar-tail operand order.
  for(;i<packed;++i){auto& width=next.Control_Widths.First[i];width=width+delta;Check_Width(width);}
  for(;i<count;++i){auto& width=next.Control_Widths.First[i];width=delta+width;Check_Width(width);}
 });
}
bool Clear_Terrain_Track_Points(Terrain_Spline& s){
 if(Frozen())return false;Edit(s,[](Terrain_Spline& next){next.Curve.Points.Last=next.Curve.Points.First;next.Control_Widths.Last=next.Control_Widths.First;next.Selected=-1;});return true;
}
Cubic_Point Selected_Terrain_Track_Point(const Terrain_Spline& s)noexcept{return s.Selected>=0&&std::size_t(s.Selected)<s.Curve.Points.size()?s.Curve.Points.First[s.Selected]:Cubic_Point{};}
float Selected_Terrain_Track_Width(const Terrain_Spline& s)noexcept{return Selected(s)?s.Control_Widths.First[s.Selected]:0;}
bool Select_Nearest_Terrain_Track_Point(Terrain_Spline& s,const Cubic_Point& target){
 // Selection uses XY distance and the recovered Lifetime field as pick radius.
 // A tie retains the first control and the radius itself is excluded.
 s.Selected=-1;if(!std::isfinite(target.X)||!std::isfinite(target.Y))return false;
 float best=1e17f;int index=-1;for(std::size_t i=0;i<s.Curve.Points.size();++i){const auto& p=s.Curve.Points.First[i];const float dx=p.X-target.X,dy=p.Y-target.Y,distance=std::sqrt(dy*dy+dx*dx);if(distance<best){best=distance;index=int(i);}}
 if(index<0||!(best<s.Lifetime))return false;s.Selected=index;return true;
}
void Resample_Terrain_Track(Terrain_Spline& s){if(Frozen())return;Cursor cursor;Terrain_Spline next;Clone(next,s);Sample(next);Publish(s,next);cursor.Commit=true;}
void Build_Terrain_Track_Mesh(Terrain_Spline& s){if(Frozen())return;Cursor cursor;Terrain_Spline next;Clone(next,s);Sample(next);Publish(s,next);cursor.Commit=true;}
void Set_Terrain_Track_Source(Terrain_Spline& s,void* source){if(Frozen())return;Cursor cursor;Terrain_Spline next;Clone(next,s);next.Terrain=source;next.Start=source?*reinterpret_cast<const float*>(static_cast<const std::byte*>(source)+0x2e0):0;Sample(next);Publish(s,next);cursor.Commit=true;}
bool Load_Terrain_Track(Terrain_Spline& s,ChunkReaderClass& r){if(Frozen())return false;Cursor cursor;Terrain_Spline next;Scalars(next,s);Reset_Terrain_Track(next);next.Terrain=s.Terrain;next.Start=s.Start;if(!Read(next,r))return false;Sample(next);Publish(s,next);cursor.Commit=true;return true;}
bool Load_Terrain_Tracks(Terrain_Source& source,ChunkReaderClass& r){
 if(r.Depth<=0||r.Micro_Active||r.Cur_Chunk_Id()!=9)return false;Cursor cursor;Values<std::unique_ptr<Terrain_Spline>> pending;
 while(!End(r)){auto track=std::make_unique<Terrain_Spline>();if(!Load_Terrain_Track(*track,r))return false;Set_Terrain_Track_Source(*track,&source);pending.push_back(std::move(track));}
 auto& list=source.Tracks;const int cache=list.Cache;std::size_t attached=0;try{for(auto& track:pending){net::Attach_Membership(&list,static_cast<MultiLinkedListMember*>(track.get()),true);++attached;}}catch(...){for(std::size_t i=0;i<attached;++i)net::Detach_Membership(&list,static_cast<MultiLinkedListMember*>(pending[i].get()));list.Cache=cache;throw;}
 for(auto& track:pending){track->AddRef();track.release();}source.Dirty=1;cursor.Commit=true;return true;
}
}
