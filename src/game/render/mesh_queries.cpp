#include "game/render/collision_walk.hpp"
#include "segment_box.hpp"
#include "mesh_queries.hpp"
#include "mesh_collision.hpp"
#include "game/anim/animation_math.hpp"
#include "core/hook.hpp"
#include <cmath>
#include <cstring>
#include <stdexcept>
#include <vector>
namespace engine::graphics {
namespace {
struct RayBox {float Minimum[3],Maximum[3],Origin[3],Direction[3],Parameter;bool OriginInside;std::uint8_t Padding35[3];std::int32_t Axis,Side;};
struct RayBoxWork {float Min[3],Max[3],Origin[3],Direction[3],Fraction;std::uint8_t Inside,Padding[3];std::int32_t Axis,Side;};
struct RayResult {std::uint8_t ComputePoint,Inside,Padding[2];float Fraction;std::uint32_t Unknown08;float Normal[3],Point[3];};
struct Transform {float M[3][4];};
static_assert(sizeof(RayBox)==0x40&&sizeof(RayResult)==0x24);
}
struct SegmentFrame {
    float Start_0[3];
    float End_c[3];
    float Delta_18[3];
    float Unit_24[3];
    float LengthSq_30;
    float Length_34;
};
static_assert(offsetof(SegmentFrame, End_c) == 0xc);
static_assert(offsetof(SegmentFrame, Delta_18) == 0x18);
static_assert(offsetof(SegmentFrame, Unit_24) == 0x24);
static_assert(offsetof(SegmentFrame, LengthSq_30) == 0x30);
static_assert(offsetof(SegmentFrame, Length_34) == 0x34);
static_assert(sizeof(SegmentFrame) == 0x38);

void Set_Query_Segment(void* out, const float* start, const float* end) {
    auto* segment = static_cast<SegmentFrame*>(out);
    const float ax = start[0];
    const float ay = start[1];
    const float az = start[2];
    const float bx = end[0];
    const float by = end[1];
    const float bz = end[2];
    segment->Start_0[0] = ax;
    segment->Start_0[1] = ay;
    segment->Start_0[2] = az;
    segment->End_c[0] = bx;
    segment->End_c[1] = by;
    segment->End_c[2] = bz;

    const float dx = bx - ax;
    const float dy = by - ay;
    const float dz = bz - az;
    segment->Delta_18[0] = dx;
    segment->Delta_18[1] = dy;
    segment->Delta_18[2] = dz;

    // Sum order as in the original: (dy*dy + dx*dx) + dz*dz.
    const float lengthSq = (dy * dy + dx * dx) + dz * dz;
    const float length = std::sqrt(lengthSq);
    segment->LengthSq_30 = lengthSq;
    const float inverse = 1.0f / length;
    segment->Length_34 = length;
    segment->Unit_24[0] = inverse * dx;
    segment->Unit_24[1] = inverse * dy;
    segment->Unit_24[2] = inverse * dz;
}
struct Ray_Test_Ray {
    float Origin_00[3];
    std::uint8_t Unknown_0c[0x0c];
    float Direction_18[3];
};
static_assert(offsetof(Ray_Test_Ray, Direction_18) == 0x18);

struct Ray_Test_Triangle {
    const float* Vertex0_00;
    std::uint8_t Unknown_08[0x10];
    float Edge1_18[3];
    float Edge2_24[3];
};
static_assert(offsetof(Ray_Test_Triangle, Edge1_18) == 0x18);
static_assert(offsetof(Ray_Test_Triangle, Edge2_24) == 0x24);

struct Ray_Test_Hit {
    std::uint8_t Want_Normal_00;
    std::uint8_t Unknown_01[3];
    float T_04;
    std::uint8_t Unknown_08[4];
    float Normal_0c[3];
    float Point_18[3];
};
static_assert(offsetof(Ray_Test_Hit, T_04) == 0x04);
static_assert(offsetof(Ray_Test_Hit, Normal_0c) == 0x0c);
static_assert(offsetof(Ray_Test_Hit, Point_18) == 0x18);



bool Query_Ray_Triangle(void* ray_pointer,void* triangle_pointer,void* hit_pointer) {
    auto* ray=static_cast<Ray_Test_Ray*>(ray_pointer);auto* triangle=static_cast<Ray_Test_Triangle*>(triangle_pointer);auto* hit=static_cast<Ray_Test_Hit*>(hit_pointer);
    const float eps = 9.999999747378752e-05f;
    const float one = 1.0f;
    const float* origin = ray->Origin_00;
    const float* direction = ray->Direction_18;
    const float* edge1 = triangle->Edge1_18;
    const float* edge2 = triangle->Edge2_24;
    const float* vertex0 = triangle->Vertex0_00;

    // p = direction x edge2
    const float p_x = edge2[2] * direction[1] - edge2[1] * direction[2];
    const float p_y = -(edge2[2] * direction[0] - edge2[0] * direction[2]);
    const float p_z = direction[0] * edge2[1] - direction[1] * edge2[0];

    const float det = (p_y * edge1[1] + p_x * edge1[0]) + p_z * edge1[2];
    if (eps > std::fabs(det)) {
        return false;
    }

    // t vector = origin - vertex0
    const float t_x = origin[0] - vertex0[0];
    const float t_y = origin[1] - vertex0[1];
    const float t_z = origin[2] - vertex0[2];
    const float inverse = one / det;

    const float u = ((t_y * p_y + t_x * p_x) + t_z * p_z) * inverse;
    if (0.0f > u) {
        return false;
    }
    if (u > one) {
        return false;
    }

    // q = t vector x edge1
    const float q_x = t_y * edge1[2] - t_z * edge1[1];
    const float q_y = t_z * edge1[0] - t_x * edge1[2];
    const float q_z = t_x * edge1[1] - t_y * edge1[0];

    const float v = ((q_y * direction[1] + q_x * direction[0]) + q_z * direction[2]) * inverse;
    if (0.0f > v) {
        return false;
    }
    if (v + u > one) {
        return false;
    }

    const float t = ((q_y * edge2[1] + q_x * edge2[0]) + q_z * edge2[2]) * inverse;
    if (!(t > 0.0f)) {
        return false;
    }
    if (!(hit->T_04 > t)) {
        return false;
    }

    hit->T_04 = t;
    if (hit->Want_Normal_00 == 0) {
        return true;
    }

    // Normal = edge1 x edge2, normalised in place.
    hit->Normal_0c[0] = edge2[2] * edge1[1] - edge2[1] * edge1[2];
    hit->Normal_0c[1] = edge1[2] * edge2[0] - edge2[2] * edge1[0];
    hit->Normal_0c[2] = edge2[1] * edge1[0] - edge1[1] * edge2[0];
    normalize_constraint_vector(hit->Normal_0c);

    // The hit point is origin + t * direction. (The original's ZF test after the pointer add
    // cannot be taken for a valid record, so the point is always written.)
    hit->Point_18[0] = t * direction[0] + origin[0];
    hit->Point_18[1] = t * direction[1] + origin[1];
    hit->Point_18[2] = t * direction[2] + origin[2];
    return true;
}

bool Query_Box_Candidate(void* self) {
    auto* box = static_cast<RayBox*>(self);
    std::int32_t side[3];
    float plane[3]{};
    bool inside = true;
    for (int i = 0; i < 3; ++i) {
        if (box->Minimum[i] > box->Origin[i]) { side[i] = 0; plane[i] = box->Minimum[i]; inside = false; }
        else if (box->Origin[i] > box->Maximum[i]) { side[i] = 1; plane[i] = box->Maximum[i]; inside = false; }
        else side[i] = 2;
    }
    if (inside) { box->Parameter = 0.0f; box->OriginInside = true; return true; }
    float candidate[3];
    for (int i = 0; i < 3; ++i) {
        candidate[i] = side[i] == 2 || box->Direction[i] == 0.0f
            ? -1.0f : (plane[i] - box->Origin[i]) / box->Direction[i];
    }
    int axis = 0;
    if (candidate[1] > candidate[axis]) axis = 1;
    if (candidate[2] > candidate[axis]) axis = 2;
    const float parameter = candidate[axis];
    // Ordered > comparisons deliberately accept unordered values, like COMISS/JA.
    if (0.0f > parameter) return false;
    for (int i = 0; i < 3; ++i) {
        if (i == axis) continue;
        const float hit = parameter * box->Direction[i] + box->Origin[i];
        if (box->Minimum[i] > hit || hit > box->Maximum[i]) return false;
    }
    box->Side = side[axis]; box->Parameter = parameter;
    box->OriginInside = false; box->Axis = axis;
    return true;
}
bool Query_Ray_Box(const float* ray,const float* box,void* output) {
    auto* result=static_cast<RayResult*>(output);
    RayBoxWork work;
    for(int i=0;i<3;++i) {work.Min[i]=box[i]-box[i+3];work.Max[i]=box[i+3]+box[i];work.Origin[i]=ray[i];work.Direction[i]=ray[i+6];}
    if(!static_cast<bool>(Query_Box_Candidate(&work))) return false;
    if(work.Inside) {result->Inside=1;return true;}
    if(!(work.Fraction<result->Fraction)) return false;
    result->Fraction=work.Fraction;
    const auto normal_index=static_cast<std::int64_t>(work.Side)+static_cast<std::int64_t>(work.Axis)*2;
    constexpr float normals[6][3]={{-1,0,0},{1,0,0},{0,-1,0},{0,1,0},{0,0,-1},{0,0,1}};
    const auto* normal=normals[normal_index];
    result->Normal[0]=normal[0];result->Normal[1]=normal[1];result->Normal[2]=normal[2];
    if(result->ComputePoint) {
        // Original computes/stores Z,Y,X in that order (ray and result can alias).
        const float y_direction=ray[7],x_direction=ray[6],y_origin=ray[1],x_origin=ray[0];
        result->Point[2]=work.Fraction*ray[8]+ray[2];
        result->Point[1]=work.Fraction*y_direction+y_origin;
        result->Point[0]=work.Fraction*x_direction+x_origin;
    }
    return true;
}
void Invert_Query_Transform(const void* ptr, void* out) {
    const Transform m=*static_cast<const Transform*>(ptr); auto* d=static_cast<Transform*>(out);
    float v[3][3]={{m.M[0][0],m.M[1][0],m.M[2][0]}, {m.M[0][1],m.M[1][1],m.M[2][1]}, {m.M[0][2],m.M[1][2],m.M[2][2]}};
    const float scale=(v[0][0]*v[0][0]+v[0][1]*v[0][1])+v[0][2]*v[0][2];
    // Unordered comparisons take the reciprocal path, just like JBE/JA.
    if (!(0.0001f>scale-1.0f && 0.0001f>1.0f-scale)) {
        const float inverse=1.0f/scale;
        for(auto& row:v) for(auto& x:row) x*=inverse;
    }
    for(int r=0;r<3;++r) {
        for(int c=0;c<3;++c) d->M[r][c]=v[r][c];
        d->M[r][3]=((-m.M[0][3])*v[r][0]+v[r][1]*(-m.M[1][3]))+v[r][2]*(-m.M[2][3]);
    }
}

namespace {
struct Triangle {const Mesh_Point* Vertices[3];float Edge1[3],Edge2[3];};
bool Triangle_Hit(const alD3dMesh& mesh,unsigned index,Mesh_Query& query){
 if(index>=static_cast<unsigned>(mesh.Primitives))throw std::out_of_range("Mesh collision triangle index");
 Triangle triangle{};for(unsigned i=0;i<3;++i){const auto vertex=mesh.CPU.Indices.First[index*3+i];if(vertex>=mesh.CPU.Positions.size())throw std::out_of_range("Mesh collision vertex index");triangle.Vertices[i]=mesh.CPU.Positions.First+vertex;}
 for(unsigned a=0;a<3;++a){const auto* p=reinterpret_cast<const float*>(triangle.Vertices[0]);triangle.Edge1[a]=reinterpret_cast<const float*>(triangle.Vertices[1])[a]-p[a];triangle.Edge2[a]=reinterpret_cast<const float*>(triangle.Vertices[2])[a]-p[a];}
 return Query_Ray_Triangle(&query.Ray,&triangle,query.Hit);
}
}
std::uint32_t Query_Mesh_Triangles(void* pointer,void* input){
 if(!pointer||!input)return 0;const auto& mesh=*static_cast<const alD3dMesh*>(pointer);auto& query=*static_cast<Mesh_Query*>(input);if(!query.Hit)return 0;
 if(mesh.Primitives<0||static_cast<std::size_t>(mesh.Primitives)>mesh.CPU.Indices.size()/3)throw std::out_of_range("Mesh collision triangle storage");
 std::uint32_t hit=0;const auto* tree=mesh.Collision;
 if(!tree||tree->Records.size()==0){for(int i=0;i<mesh.Primitives;++i)hit|=static_cast<std::uint32_t>(Triangle_Hit(mesh,i,query));return hit;}
 const Segment_Box_Test segment(reinterpret_cast<const float*>(&query.Ray));
 if (collision_walk::Enabled()) {
  const auto walk = collision_walk::Find(*tree);
  if (walk.nodes) {
   for (unsigned cursor = 0; cursor < walk.size;) {
    const auto& node = walk.nodes[cursor++];
    if (!segment.Intersects(node.bounds)) {
     cursor = node.escape;
     continue;
    }
    if (!node.count) continue;
    if (std::size_t(node.index) + node.count > tree->Words.size())
     throw std::out_of_range("Mesh collision leaf range");
    for (unsigned i = 0; i < node.count; ++i)
     hit |= static_cast<std::uint32_t>(Triangle_Hit(mesh, tree->Words.First[node.index+i], query));
   }
   return hit;
  }
 }
 struct Work {std::size_t Index;float Minimum[3],Maximum[3];};
 // Descend left immediately. Only right siblings need storage. Loaded
 // mod trees can be deeper than generated trees, so keep an overflow path.
 Work pending[32], work{};
 std::size_t count=0,visited=0;
 std::vector<Work> overflow;
 std::memcpy(work.Minimum,tree->Origin,12);
 std::memcpy(work.Maximum,tree->Extents,12);
 for(;;){
  if(work.Index>=tree->Records.size()||++visited>tree->Records.size())throw std::out_of_range("Mesh collision tree topology");
  Quantized_Mesh_Node node;
  std::memcpy(&node,tree->Records.First+work.Index,sizeof node);
  float bounds[6];
  for(unsigned a=0;a<3;++a){
   const float span=work.Maximum[a]-work.Minimum[a];
   const float lower=float(node.Minimum[a])*0.003921568859368563f*span+work.Minimum[a];
   const float upper=float(node.Maximum[a])*0.003921568859368563f*span+work.Minimum[a];
   work.Minimum[a]=lower;
   work.Maximum[a]=upper;
   bounds[a]=(upper+lower)*.5f;
   bounds[a+3]=std::fabs(upper-lower)*.5f;
  }
  if(segment.Intersects(bounds)){
   if(!node.Count){
    work.Index=static_cast<std::uint16_t>(node.Index+1);
    if(count<32)pending[count++]=work;
    else overflow.push_back(work);
    work.Index=node.Index;
    continue;
   }
   if(static_cast<std::size_t>(node.Index)+node.Count>tree->Words.size())throw std::out_of_range("Mesh collision leaf range");
   for(unsigned i=0;i<node.Count;++i)hit|=static_cast<std::uint32_t>(Triangle_Hit(mesh,tree->Words.First[node.Index+i],query));
  }
  if(!overflow.empty()){work=overflow.back();overflow.pop_back();}
  else if(count)work=pending[--count];
  else break;
 }
 return hit;
}
std::uint32_t Query_Mesh_If_Present(void* mesh,void* query){return mesh?Query_Mesh_Triangles(mesh,query):0;}
}
REIMPL_REPLACE(0x14014e100,engine::graphics::Set_Query_Segment);
REIMPL_REPLACE(0x14020c410,engine::graphics::Query_Ray_Triangle);
REIMPL_REPLACE(0x14020cd70,engine::graphics::Query_Box_Candidate);
REIMPL_REPLACE(0x14020c6d0,engine::graphics::Query_Ray_Box);
REIMPL_REPLACE(0x14022d410,engine::graphics::Invert_Query_Transform);
REIMPL_REPLACE(0x140188630,engine::graphics::Query_Mesh_Triangles);
REIMPL_REPLACE(0x14013e900,engine::graphics::Query_Mesh_If_Present);
