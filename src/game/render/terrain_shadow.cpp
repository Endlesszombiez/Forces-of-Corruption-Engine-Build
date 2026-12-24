#include "terrain_normals.hpp"
#include "terrain_shadow.hpp"
#include "game/foundation/memory.hpp"
#include "game/threading/thread_identity.hpp"
#include "transform_state.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstring>
#include <limits>
#include <memory>
#include <stdexcept>
#include <immintrin.h>
#include <windows.h>
namespace engine::graphics {
namespace {
struct Cell {std::int16_t Height;std::uint16_t Flags;};
struct Grid {std::byte Pad[0x10];std::int32_t Width,Height;std::byte Gap[8];Cell* Cells;std::byte Gap28[0x74];float Spacing,Inverse_Spacing,Height_Scale;};
static_assert(offsetof(Grid,Spacing)==0x9c&&offsetof(Grid,Height_Scale)==0xa4);
bool Frozen(){return GetCurrentThreadId()==*engine::threading::Main_Id_Field<std::uint32_t>()&&*Render_Pass_Active_Field<std::uint8_t>();}
bool Equal(float a,float b){return a==b||std::isnan(a)||std::isnan(b);}
std::int32_t Floor(float x){auto n=_mm_cvttss_si32(_mm_set_ss(x));if(n!=INT32_MIN&&static_cast<float>(n)!=x)n-=std::signbit(x)?1:0;return n;}
float Height(const Grid& g,int x,int y){return float(g.Cells[std::size_t(std::clamp(y,0,g.Height-1))*g.Width+std::clamp(x,0,g.Width-1)].Height)*g.Height_Scale;}
void Validate(const Grid& g){if(g.Width<=0||g.Height<=0||!g.Cells||!std::isfinite(g.Spacing)||!std::isfinite(g.Inverse_Spacing)||!std::isfinite(g.Height_Scale))throw std::invalid_argument("Invalid terrain heightfield");}
template<class T>struct Free {void operator()(T* p)const noexcept{foundation::Deallocate(p);}};
void Sample_Normal(void* terrain,float x,float y,float* position,float* normal){Sample_Terrain_Surface(terrain,x,y,position,normal);}

}
void* Terrain_Shadow_Blob::operator new(std::size_t n){return foundation::Allocate(n);}
void Terrain_Shadow_Blob::operator delete(void* p)noexcept{foundation::Deallocate(p);}
Terrain_Shadow_Blob::Terrain_Shadow_Blob(){const float origin[3]{},size[2]{1,1};Set_Transform(origin,0,size,1);}
Terrain_Shadow_Blob::~Terrain_Shadow_Blob(){Free_Geometry();}
void Terrain_Shadow_Blob::Destroy(){delete this;}
void Terrain_Shadow_Blob::Free_Geometry()noexcept{foundation::Deallocate(Vertices);foundation::Deallocate(Indices);Vertices=nullptr;Indices=nullptr;}
void Terrain_Shadow_Blob::Update_Color(){
 if(!Terrain)return;float r=Color[0],g=Color[1],b=Color[2],a=Opacity;
 if(Blend==1){r*=a;g*=a;b*=a;a*=a;}else if(Blend==2)a=Color[3];
 else if(Blend==3){auto invert=[a](float c){if(Equal(c,1))return 0.f;if(c==0)return 1.f;return c+(1-a);};r=invert(r);g=invert(g);b=invert(b);}
 else if(Blend==12){float point[3],normal[3];Sample_Normal(Terrain,Position[0],Position[1],point,normal);float x=Matrix[0],y=Matrix[1],z=-((y*normal[1]+x*normal[0])*(1.f/normal[2]));float length=y*y+x*x+z*z;if(length>0){const float half=length*.5f;float inverse=std::bit_cast<float>(0x5f375a86-(std::bit_cast<std::int32_t>(length)>>1));inverse=(1.5f-half*inverse*inverse)*inverse;inverse=(1.5f-inverse*half*inverse)*inverse;x*=inverse;y*=inverse;z*=inverse;}r=(x+1)*.5f;g=(y+1)*.5f;b=(z+1)*.5f;}
 auto convert=[](float x){return static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(x*255.f)));};
 Packed=((((convert(r)&255)|(convert(a)<<8))<<8)|(convert(g)&255))<<8|(convert(b)&255);
}
void Terrain_Shadow_Blob::Build_Geometry(){
 if(Frozen()||!Terrain)return;const auto& grid=*static_cast<const Grid*>(Terrain);Validate(grid);
 const int x0=std::clamp(Floor((Center[0]-Extents[0])*grid.Inverse_Spacing),0,grid.Width),y0=std::clamp(Floor((Center[1]-Extents[1])*grid.Inverse_Spacing),0,grid.Height);
 const auto next=[](int n){return std::bit_cast<int>(static_cast<unsigned>(n)+1u);};
 const int x1=std::clamp(next(Floor((Center[0]+Extents[0])*grid.Inverse_Spacing)),0,grid.Width),y1=std::clamp(next(Floor((Center[1]+Extents[1])*grid.Inverse_Spacing)),0,grid.Height);
 const auto columns=std::int64_t(x1)-x0+1,rows=std::int64_t(y1)-y0+1;
 if(columns<=0||rows<=0)throw std::invalid_argument("Invalid shadow footprint");const auto vertices=columns*rows;
 if(vertices>65536)throw std::length_error("Terrain shadow exceeds 16-bit geometry");
 const auto indices=(columns-1)*(rows-1)*6;
 if(!indices){MinX=x0;MaxX=x1;MinY=y0;MaxY=y1;Vertex_Count=Index_Count=0;return;}
 const auto previousPacked=Packed;Update_Color();const auto packed=Packed;Packed=previousPacked;
 std::unique_ptr<Shadow_Vertex,Free<Shadow_Vertex>> newVertices;std::unique_ptr<std::uint16_t,Free<std::uint16_t>> newIndices;
 const bool grow=vertices>Vertex_Count||indices>Index_Count||!Vertices||!Indices;
 if(grow){newVertices.reset(static_cast<Shadow_Vertex*>(foundation::Allocate(std::size_t(vertices)*sizeof(Shadow_Vertex))));newIndices.reset(static_cast<std::uint16_t*>(foundation::Allocate(std::size_t(indices)*2)));}
 auto* vertex=grow?newVertices.get():Vertices;auto* index=grow?newIndices.get():Indices;
 float low=Height(grid,x0,y0),high=low;
 for(int row=0;row<rows;++row)for(int column=0;column<columns;++column){const int y=y0+row,x=x0+column;const float px=float(x)*grid.Spacing,py=float(y)*grid.Spacing,pz=Height(grid,x,y);
  vertex->Position[0]=px;vertex->Position[1]=py;vertex->Position[2]=pz+.1f;vertex->Color=packed;vertex->UV[0]=(Inverse[2]*pz+Inverse[3])+(Inverse[1]*py+Inverse[0]*px);vertex->UV[1]=1.f-((Inverse[5]*py+Inverse[4]*px)+(Inverse[6]*pz+Inverse[7]));++vertex;
  low=pz<low?pz:low;high=pz>high?pz:high;
  if(x!=x1&&y!=y1){const auto a=std::uint16_t((y-y0)*columns+x-x0),b=std::uint16_t((y-y0+1)*columns+x-x0);index[0]=a;index[1]=a+1;index[2]=b+1;index[3]=a;index[4]=b+1;index[5]=b;index+=6;}
 }
 if(grow){Free_Geometry();Vertices=newVertices.release();Indices=newIndices.release();}
 Packed=packed;Maximum_Height=high;Extents[2]=high-low;MinX=x0;MaxX=x1;MinY=y0;MaxY=y1;Vertex_Count=static_cast<int>(vertices);Index_Count=static_cast<int>(indices);
}
void Terrain_Shadow_Blob::Set_Transform(const float* position,float angle,const float* size,float opacity){
 if(Frozen())return;
 if(Equal(Position[0],position[0])&&Equal(Position[1],position[1])&&Equal(Position[2],position[2])&&Equal(Angle,angle)&&Equal(Size[0],size[0])&&Equal(Size[1],size[1])){if(!Equal(opacity,Opacity))Update_Color();return;}
 // Geometry allocation is transactional; restore all data fields on failure.
 std::array<std::byte,0x128> old;std::memcpy(old.data(),reinterpret_cast<std::byte*>(this)+0x20,old.size());
 try{Size[0]=size[0];Size[1]=size[1];Angle=angle;std::memcpy(Position,position,12);Position[2]=0;Opacity=opacity;
  const auto exponent=std::bit_cast<std::uint32_t>(angle)&0x7f800000;const float sine=exponent>0x1d000000?std::sin(angle):angle,cosine=exponent>0x1d000000?std::cos(angle):1.f;
  const float matrix[12]={cosine*size[0],sine*size[1],0,position[0],sine*size[0],-cosine*size[1],0,position[1],0,0,1,0};std::memcpy(Matrix,matrix,sizeof matrix);
  for(int row=0;row<3;++row)Matrix[row*4+3]-=(Matrix[row*4]+Matrix[row*4+1])*.5f;
  leaf::Invert_Affine_Matrix_RC(Matrix,Inverse);
  for(int row=0;row<3;++row){Corners[0][row]=Matrix[row*4+3];Corners[1][row]=Matrix[row*4+3]+Matrix[row*4+1];Corners[2][row]=(Matrix[row*4+1]+Matrix[row*4])+Matrix[row*4+3];Corners[3][row]=Matrix[row*4+3]+Matrix[row*4];}
  Center[0]=((Corners[0][0]+Corners[1][0])+Corners[2][0]+Corners[3][0])*.25f;Center[1]=((Corners[1][1]+Corners[0][1])+Corners[2][1]+Corners[3][1])*.25f;Center[2]=((Corners[1][2]+Matrix[11])+Corners[2][2]+Corners[3][2])*.25f;
  for(int k=0;k<2;++k){const auto minimum=std::min(std::min(Corners[0][k],Corners[1][k]),std::min(Corners[2][k],Corners[3][k]));const auto maximum=std::max(std::max(Corners[0][k],Corners[1][k]),std::max(Corners[2][k],Corners[3][k]));const auto furthest=std::fabs(minimum)>std::fabs(maximum)?minimum:maximum;Extents[k]=std::fabs(std::fabs(Center[k])-std::fabs(furthest));}Extents[2]=0;
  Build_Geometry();
 }catch(...){std::memcpy(reinterpret_cast<std::byte*>(this)+0x20,old.data(),old.size());throw;}
}
void Set_Shadow_Active(void* p,std::uint8_t value){if(!Frozen())*(static_cast<std::uint8_t*>(p)+0x2c)=value;}
void* Construct_Terrain_Shadow(void* p){return ::new(p)Terrain_Shadow_Blob;}
void* Destroy_Terrain_Shadow(void* p){static_cast<Terrain_Shadow_Blob*>(p)->~Terrain_Shadow_Blob();return *static_cast<void**>(p);}
void* Delete_Terrain_Shadow(void* p,std::uint32_t flags){Destroy_Terrain_Shadow(p);if(flags&1)foundation::Deallocate(p);return p;}
}
namespace {
using S=engine::graphics::Terrain_Shadow_Blob;
void Geometry(void* p){static_cast<S*>(p)->Build_Geometry();}
void Transform(void* p,const float* v,float a,const float* s,float o){static_cast<S*>(p)->Set_Transform(v,a,s,o);}
void Free(void* p){static_cast<S*>(p)->Free_Geometry();}
void Color(void* p){static_cast<S*>(p)->Update_Color();}
void* Delete_Member(void* p,std::uint32_t flags){return engine::graphics::Delete_Terrain_Shadow(static_cast<std::byte*>(p)-0x10,flags);}
}
REIMPL_REPLACE(0x14012f3e0,engine::graphics::Construct_Terrain_Shadow);
REIMPL_REPLACE(0x14012f4e0,engine::graphics::Destroy_Terrain_Shadow);
REIMPL_REPLACE(0x1401309d0,engine::graphics::Delete_Terrain_Shadow);
REIMPL_REPLACE(0x14013097c,Delete_Member);
REIMPL_REPLACE(0x14012f570,Transform);
REIMPL_REPLACE(0x140130230,Geometry);
REIMPL_REPLACE(0x1401306d0,Free);
REIMPL_REPLACE(0x14012ff60,Color);

REIMPL_REPLACE(0x14012fba0,engine::graphics::Set_Shadow_Active);
