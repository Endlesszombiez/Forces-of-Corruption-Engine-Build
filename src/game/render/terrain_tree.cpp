#include "terrain_tree.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cmath>
#include <limits>
#include <stdexcept>
namespace engine::graphics {
namespace {
struct Bounds {std::int32_t X0,X1,Y0,Y1;float Scale;};
void Validate(const Bounds& b){
 if(b.X1<b.X0||b.Y1<b.Y0||std::int64_t(b.X1)-b.X0>INT32_MAX||std::int64_t(b.Y1)-b.Y0>INT32_MAX||!std::isfinite(b.Scale)||b.Scale<=0)
  throw std::invalid_argument("Invalid terrain tree bounds");
 for(auto v:{b.X0,b.X1,b.Y0,b.Y1})if(!std::isfinite(float(v)*b.Scale))throw std::invalid_argument("Terrain tree bounds overflow");
}
Terrain_Query_Node* Build_Node(Terrain_Query_Node* n,const Bounds& b){
 *n={};n->X=n->Y=-1;n->Plane[0]=1;
 const float x0=float(b.X0)*b.Scale,x1=float(b.X1)*b.Scale,y0=float(b.Y0)*b.Scale,y1=float(b.Y1)*b.Scale;
 n->Box[0]=(x1+x0)*.5f;n->Box[1]=(y1+y0)*.5f;n->Box[2]=(x1-x0)*.5f;n->Box[3]=(y1-y0)*.5f;
 const auto w=b.X1-b.X0,h=b.Y1-b.Y0;
 if(w<2&&h<2){n->X=b.X0;n->Y=b.Y0;return n;}
 auto lower=b,upper=b;
 if(w<h){const auto middle=b.Y0+h/2;lower.Y1=upper.Y0=middle;n->Plane[0]=0;n->Plane[1]=1;n->Split=float(middle)*b.Scale;}
 else{const auto middle=b.X0+w/2;lower.X1=upper.X0=middle;n->Split=float(middle)*b.Scale;}
 // Attach each allocation before recursion so every exceptional exit can clean it.
 try{
  n->Right=static_cast<Terrain_Query_Node*>(foundation::Allocate(sizeof(*n)));Build_Node(n->Right,lower);
  n->Left=static_cast<Terrain_Query_Node*>(foundation::Allocate(sizeof(*n)));Build_Node(n->Left,upper);
 }catch(...){Clear_Terrain_Tree_Children(n);throw;}
 return n;
}
}
void* Initialize_Terrain_Tree(void* p)noexcept{auto& t=*static_cast<Terrain_Query_Tree*>(p);t.Count=0;t.Root=nullptr;return p;}
void Clear_Terrain_Tree_Children(void* p)noexcept{
 auto& n=*static_cast<Terrain_Query_Node*>(p);
 if(n.Left){Delete_Terrain_Tree_Node(n.Left,1);n.Left=nullptr;}
 if(n.Right){Delete_Terrain_Tree_Node(n.Right,1);n.Right=nullptr;}
}
void* Delete_Terrain_Tree_Node(void* p,std::uint32_t flags)noexcept{
 Clear_Terrain_Tree_Children(p);if(flags&1)foundation::Deallocate_Sized(p,sizeof(Terrain_Query_Node));return p;
}
void Destroy_Terrain_Tree_Root(void* p)noexcept{
 auto& t=*static_cast<Terrain_Query_Tree*>(p);if(t.Root){Delete_Terrain_Tree_Node(t.Root,1);t.Root=nullptr;}
 // Existing callers may still inspect the previous count after destruction.
}
void Number_Terrain_Tree_Nodes(void* p,std::uint32_t* next)noexcept{
 auto* n=static_cast<Terrain_Query_Node*>(p);
 do{n->Height_Index=std::bit_cast<std::int32_t>((*next)++);if(n->Right)Number_Terrain_Tree_Nodes(n->Right,next);n=n->Left;}while(n);
}
void* Construct_Terrain_Tree_Node(void* p,const std::int32_t* raw){
 const Bounds b{raw[0],raw[1],raw[2],raw[3],std::bit_cast<float>(raw[4])};Validate(b);return Build_Node(static_cast<Terrain_Query_Node*>(p),b);
}
std::uint32_t Build_Terrain_Tree(void* p,std::int32_t width,std::int32_t height,float spacing){
 const Bounds b{0,width,0,height,spacing};Validate(b);
 const auto cells=std::uint64_t(width?width:1)*std::uint64_t(height?height:1);
 if(cells>(std::uint64_t(INT32_MAX)+1)/2)throw std::length_error("Terrain tree node count overflow");
 auto* root=static_cast<Terrain_Query_Node*>(foundation::Allocate(sizeof(Terrain_Query_Node)));
 try{Build_Node(root,b);}catch(...){foundation::Deallocate_Sized(root,sizeof(*root));throw;}
 std::uint32_t next=0;Number_Terrain_Tree_Nodes(root,&next);
 auto& t=*static_cast<Terrain_Query_Tree*>(p);Destroy_Terrain_Tree_Root(&t);t.Root=root;t.Count=next;return next;
}
}
REIMPL_REPLACE(0x1401b9eb0,engine::graphics::Initialize_Terrain_Tree);
REIMPL_REPLACE(0x1401ba000,engine::graphics::Construct_Terrain_Tree_Node);
REIMPL_REPLACE(0x1401b9f50,engine::graphics::Build_Terrain_Tree);
REIMPL_REPLACE(0x1401ba470,engine::graphics::Number_Terrain_Tree_Nodes);
REIMPL_REPLACE(0x1401ba4b0,engine::graphics::Delete_Terrain_Tree_Node);
REIMPL_REPLACE(0x1401ba240,engine::graphics::Clear_Terrain_Tree_Children);
REIMPL_REPLACE(0x1401b9ed0,engine::graphics::Destroy_Terrain_Tree_Root);
