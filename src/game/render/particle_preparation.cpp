#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/render/particle_preparation.hpp"
#include "game/render/particle_geometry.hpp"
#include "game/render/particles.hpp"
#include "game/foundation/array_storage.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/leaf/leaf_wm/leaf_api_wm.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"
#include "game/leaf/leaf_yr/leaf_api_yr.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_xp/leaf_api_xp.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include <array>
#include <bit>
#include <cmath>
#include <cstring>
#include <xmmintrin.h>
namespace {
// Direction tables, transformed by the 3x4 matrix; original names unknown.
struct FloatTable { float Elements[0xc00]; };
static_assert(offsetof(FloatTable,Elements)==0);
struct MatrixCache { float Elements[12]; };
static_assert(sizeof(MatrixCache)==0x30);
struct TransformSelection {
    std::uint8_t Padding0[0x870]; std::int32_t Kind;
    std::uint8_t Padding874[9]; std::uint8_t UseSource;
    std::uint8_t Padding87e[0x1106-0x87e]; std::uint8_t DisableSource;
};
static_assert(offsetof(TransformSelection,Kind)==0x870);
static_assert(offsetof(TransformSelection,UseSource)==0x87d);
static_assert(offsetof(TransformSelection,DisableSource)==0x1106);
struct TransformOwner { std::uint8_t Padding0[0xe8]; const void* Selected; std::uint8_t Paddingf0[0x28]; TransformSelection* Selection; };
static_assert(offsetof(TransformOwner,Selected)==0xe8);
static_assert(offsetof(TransformOwner,Selection)==0x118);

// Keep the original shared render-thread cache. Identity must already have
// usable destinations even when the first requested matrix equals the cache.
struct Direction_Storage {
    float Triangles[0x900],Quads[0xc00];
    MatrixCache Cache{{1,0,0,0,0,1,0,0,0,0,1,0}};
    Direction_Storage(){
        std::memcpy(Triangles,engine::graphics::Particle_Rotated_Triangles(),sizeof Triangles);
        std::memcpy(Quads,engine::graphics::Particle_Rotated_Quads(),sizeof Quads);
    }
};
Direction_Storage& Storage(){static Direction_Storage state;return state;}
struct Vector3 {float X,Y,Z;};
#define CHECK_WM(T,F,O) static_assert(offsetof(T,F)==O)
struct Grid_Settings_WM {std::uint8_t Base[0x480];float Scale;std::uint8_t Gap484[0x3fb];std::uint8_t Enabled;std::uint8_t Gap880[0xc];float Distance;};CHECK_WM(Grid_Settings_WM,Scale,0x480);CHECK_WM(Grid_Settings_WM,Enabled,0x87f);CHECK_WM(Grid_Settings_WM,Distance,0x88c);
struct Grid_Owner_WM {std::uint8_t Base[0x118];Grid_Settings_WM* Settings;std::uint8_t Gap120[0xa4];float Previous[3];float Size[3];std::uint8_t Gap1dc[0x34];float Position[3];float Residual[3];};CHECK_WM(Grid_Owner_WM,Settings,0x118);CHECK_WM(Grid_Owner_WM,Previous,0x1c4);CHECK_WM(Grid_Owner_WM,Size,0x1d0);CHECK_WM(Grid_Owner_WM,Position,0x210);CHECK_WM(Grid_Owner_WM,Residual,0x21c);
constexpr std::uint32_t identity[]={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0};
struct Particle_Type_YZ {
    std::uint8_t Pad00[0x418]; std::uint32_t Kind;
    std::uint8_t Pad41C[0x454]; std::int32_t IndicesPerParticle;
    std::uint8_t Pad874[8]; std::uint8_t Sort;
};
static_assert(offsetof(Particle_Type_YZ,Kind)==0x418);
static_assert(offsetof(Particle_Type_YZ,IndicesPerParticle)==0x870);
static_assert(offsetof(Particle_Type_YZ,Sort)==0x87c);
struct Particle_Record_YZ { std::uint8_t Data[0x1c]; };
struct Particle_YZ {
    std::uint8_t Pad00[0xf8]; std::int32_t Active; std::uint8_t PadFC[4]; void* Owner;
    std::uint8_t Pad108[0x10]; Particle_Type_YZ* Type;
    std::uint8_t Pad120[0xd4]; std::int32_t Count;
    std::uint8_t Pad1F8[0x70]; std::uint8_t Cached; std::uint8_t Pad269[7];
    game_stl::Vector<Particle_Record_YZ> Particles;
    std::uint8_t Pad288[0x18]; float Detail; std::uint8_t Pad2A4[4];
    game_stl::Vector<std::uint64_t> Indices;
    std::uint8_t Pad2C0[4]; std::int32_t IndexCount;
};
static_assert(offsetof(Particle_YZ,Active)==0xf8);
static_assert(offsetof(Particle_YZ,Owner)==0x100);
static_assert(offsetof(Particle_YZ,Type)==0x118);
static_assert(offsetof(Particle_YZ,Count)==0x1f4);
static_assert(offsetof(Particle_YZ,Cached)==0x268);
static_assert(offsetof(Particle_YZ,Particles)==0x270);
static_assert(offsetof(Particle_YZ,Detail)==0x2a0);
static_assert(offsetof(Particle_YZ,Indices)==0x2a8);
static_assert(offsetof(Particle_YZ,IndexCount)==0x2c4);
}
namespace engine::graphics {
const float* Transformed_Particle_Triangles(){return Storage().Triangles;}
const float* Transformed_Particle_Quads(){return Storage().Quads;}
const float* Particle_Direction_Cache(){return Storage().Cache.Elements;}
}
namespace leaf {
using U32=std::uint32_t;
void Transform_Direction_Tables_PZ(void* self, float* const* matrix) {
    auto* owner=static_cast<TransformOwner*>(self);
    auto* sourceA=engine::graphics::Rotated_Triangles<FloatTable>();
    auto* sourceB=engine::graphics::Rotated_Quads<FloatTable>();
    auto* destinationA=reinterpret_cast<FloatTable*>(Storage().Triangles);
    auto* destinationB=reinterpret_cast<FloatTable*>(Storage().Quads);
    auto* cached=&Storage().Cache;
    owner->Selected=nullptr;
    if (!owner->Selection->UseSource) owner->Selected=owner->Selection->Kind==3 ? destinationA : destinationB;
    else if (!owner->Selection->DisableSource) owner->Selected=owner->Selection->Kind==3 ? sourceA : sourceB;
    std::size_t firstIndex=0,secondIndex=0;
    float* pfVar17;
    // UCOMISS/JNE compares unordered values as equal. Arithmetic below keeps
    // the original unrolled operation order and cache reloads.
    float fVar1;
    float fVar2;
    float fVar3;
    float fVar4;
    float fVar5;
    float fVar6;
    float fVar7;
    float fVar8;
    float fVar9;
    float fVar10;
    float fVar11;
    float fVar12;
    float fVar13;
    float fVar14;
    float fVar15;
    float fVar18;
    float fVar19;
    float fVar20;
    float fVar21;
    float fVar22;
    float fVar23;
  pfVar17 = *matrix;
  fVar1 = *pfVar17;
  fVar2 = pfVar17[1];
  fVar3 = pfVar17[2];
  fVar4 = pfVar17[3];
  fVar5 = pfVar17[4];
  fVar6 = pfVar17[5];
  fVar7 = pfVar17[6];
  fVar8 = pfVar17[7];
  fVar9 = pfVar17[8];
  fVar10 = pfVar17[9];
  fVar11 = pfVar17[10];
  fVar12 = pfVar17[0xb];
  fVar13 = fVar1;
  fVar14 = fVar2;
  fVar15 = fVar3;
  fVar18 = fVar5;
  fVar19 = fVar6;
  fVar20 = fVar7;
  fVar21 = fVar9;
  fVar22 = fVar10;
  fVar23 = fVar11;
  bool changed=false;
  for (int i=0;i<12;++i) changed |= (cached->Elements[i] < pfVar17[i] || cached->Elements[i] > pfVar17[i]);
  if (changed) {
    do {
      cached->Elements[11] = fVar12;
      cached->Elements[10] = fVar23;
      cached->Elements[9] = fVar22;
      cached->Elements[8] = fVar21;
      cached->Elements[7] = fVar8;
      cached->Elements[6] = fVar20;
      cached->Elements[5] = fVar19;
      cached->Elements[4] = fVar18;
      cached->Elements[3] = fVar4;
      cached->Elements[2] = fVar15;
      cached->Elements[1] = fVar14;
      cached->Elements[0] = fVar13;
      fVar4 = sourceA->Elements[firstIndex+1];
      fVar8 = sourceA->Elements[firstIndex+0];
      fVar12 = sourceA->Elements[firstIndex+2];
      fVar13 = sourceA->Elements[firstIndex+5];
      destinationA->Elements[firstIndex+0] =
           fVar4 * fVar2 + fVar8 * fVar1 + fVar12 * fVar3;
      fVar14 = sourceA->Elements[firstIndex+4];
      destinationA->Elements[firstIndex+1] =
           fVar4 * fVar6 + fVar8 * fVar5 + fVar12 * fVar7;
      destinationA->Elements[firstIndex+2] =
           fVar4 * fVar10 + fVar8 * fVar9 + fVar12 * fVar11;
      fVar4 = sourceA->Elements[firstIndex+3];
      fVar8 = sourceA->Elements[firstIndex+7];
      destinationA->Elements[firstIndex+3] =
           fVar14 * fVar2 + fVar4 * fVar1 + fVar13 * fVar3;
      fVar12 = sourceA->Elements[firstIndex+8];
      destinationA->Elements[firstIndex+4] =
           fVar4 * fVar5 + fVar14 * fVar6 + fVar13 * fVar7;
      destinationA->Elements[firstIndex+5] =
           fVar4 * fVar9 + fVar14 * fVar10 + fVar13 * fVar11;
      fVar4 = sourceA->Elements[firstIndex+6];
      destinationA->Elements[firstIndex+6] =
           fVar8 * fVar2 + fVar4 * fVar1 + fVar12 * fVar3;
      destinationA->Elements[firstIndex+7] =
           fVar4 * fVar5 + fVar8 * fVar6 + fVar12 * fVar7;
      destinationA->Elements[firstIndex+8] =
           fVar4 * fVar9 + fVar8 * fVar10 + fVar12 * fVar11;
      fVar4 = sourceA->Elements[firstIndex+10];
      fVar8 = sourceA->Elements[firstIndex+9];
      fVar12 = sourceA->Elements[firstIndex+11];
      fVar13 = sourceA->Elements[firstIndex+13];
      destinationA->Elements[firstIndex+9] =
           fVar4 * fVar2 + fVar8 * fVar1 + fVar12 * fVar3;
      fVar14 = sourceA->Elements[firstIndex+14];
      destinationA->Elements[firstIndex+10] =
           fVar8 * fVar5 + fVar4 * fVar6 + fVar12 * fVar7;
      destinationA->Elements[firstIndex+11] =
           fVar8 * fVar9 + fVar4 * fVar10 + fVar12 * fVar11;
      fVar4 = sourceA->Elements[firstIndex+12];
      fVar8 = sourceA->Elements[firstIndex+16];
      destinationA->Elements[firstIndex+12] =
           fVar13 * fVar2 + fVar4 * fVar1 + fVar14 * fVar3;
      fVar12 = sourceA->Elements[firstIndex+17];
      destinationA->Elements[firstIndex+13] =
           fVar4 * fVar5 + fVar13 * fVar6 + fVar14 * fVar7;
      destinationA->Elements[firstIndex+14] =
           fVar4 * fVar9 + fVar13 * fVar10 + fVar14 * fVar11;
      fVar4 = sourceA->Elements[firstIndex+15];
      destinationA->Elements[firstIndex+15] =
           fVar8 * fVar2 + fVar4 * fVar1 + fVar12 * fVar3;
      destinationA->Elements[firstIndex+16] =
           fVar4 * fVar5 + fVar8 * fVar6 + fVar12 * fVar7;
      destinationA->Elements[firstIndex+17] =
           fVar4 * fVar9 + fVar8 * fVar10 + fVar12 * fVar11;
      fVar4 = sourceA->Elements[firstIndex+19];
      fVar8 = sourceA->Elements[firstIndex+18];
      fVar12 = sourceA->Elements[firstIndex+20];
      fVar13 = sourceA->Elements[firstIndex+22];
      destinationA->Elements[firstIndex+18] =
           fVar4 * fVar2 + fVar8 * fVar1 + fVar12 * fVar3;
      fVar14 = sourceA->Elements[firstIndex+23];
      destinationA->Elements[firstIndex+19] =
           fVar8 * fVar5 + fVar4 * fVar6 + fVar12 * fVar7;
      destinationA->Elements[firstIndex+20] =
           fVar8 * fVar9 + fVar4 * fVar10 + fVar12 * fVar11;
      fVar4 = sourceA->Elements[firstIndex+21];
      destinationA->Elements[firstIndex+21] =
           fVar13 * fVar2 + fVar4 * fVar1 + fVar14 * fVar3;
      destinationA->Elements[firstIndex+22] =
           fVar4 * fVar5 + fVar13 * fVar6 + fVar14 * fVar7;
      destinationA->Elements[firstIndex+23] =
           fVar4 * fVar9 + fVar13 * fVar10 + fVar14 * fVar11;
      firstIndex += 0x18;
      fVar13 = cached->Elements[0];
      fVar14 = cached->Elements[1];
      fVar15 = cached->Elements[2];
      fVar4 = cached->Elements[3];
      fVar18 = cached->Elements[4];
      fVar19 = cached->Elements[5];
      fVar20 = cached->Elements[6];
      fVar8 = cached->Elements[7];
      fVar21 = cached->Elements[8];
      fVar22 = cached->Elements[9];
      fVar23 = cached->Elements[10];
      fVar12 = cached->Elements[11];
    } while (firstIndex < 0x900);
    do {
      fVar4 = sourceB->Elements[secondIndex+1];
      fVar8 = sourceB->Elements[secondIndex+0];
      fVar12 = sourceB->Elements[secondIndex+2];
      fVar13 = sourceB->Elements[secondIndex+4];
      destinationB->Elements[secondIndex+0] =
           fVar2 * fVar4 + fVar1 * fVar8 + fVar3 * fVar12;
      fVar14 = sourceB->Elements[secondIndex+3];
      fVar15 = sourceB->Elements[secondIndex+5];
      destinationB->Elements[secondIndex+1] =
           fVar6 * fVar4 + fVar5 * fVar8 + fVar7 * fVar12;
      destinationB->Elements[secondIndex+2] =
           fVar10 * fVar4 + fVar9 * fVar8 + fVar11 * fVar12;
      fVar4 = sourceB->Elements[secondIndex+6];
      destinationB->Elements[secondIndex+3] =
           fVar2 * fVar13 + fVar1 * fVar14 + fVar3 * fVar15;
      fVar8 = sourceB->Elements[secondIndex+8];
      fVar12 = sourceB->Elements[secondIndex+7];
      destinationB->Elements[secondIndex+4] =
           fVar6 * fVar13 + fVar5 * fVar14 + fVar7 * fVar15;
      destinationB->Elements[secondIndex+5] =
           fVar10 * fVar13 + fVar9 * fVar14 + fVar11 * fVar15;
      destinationB->Elements[secondIndex+6] =
           fVar2 * fVar12 + fVar1 * fVar4 + fVar3 * fVar8;
      destinationB->Elements[secondIndex+7] =
           fVar6 * fVar12 + fVar5 * fVar4 + fVar7 * fVar8;
      fVar13 = sourceB->Elements[secondIndex+10];
      fVar14 = sourceB->Elements[secondIndex+9];
      fVar15 = sourceB->Elements[secondIndex+11];
      destinationB->Elements[secondIndex+8] =
           fVar10 * fVar12 + fVar9 * fVar4 + fVar11 * fVar8;
      fVar4 = sourceB->Elements[secondIndex+12];
      destinationB->Elements[secondIndex+9] =
           fVar2 * fVar13 + fVar1 * fVar14 + fVar3 * fVar15;
      fVar8 = sourceB->Elements[secondIndex+14];
      fVar12 = sourceB->Elements[secondIndex+13];
      destinationB->Elements[secondIndex+10] =
           fVar6 * fVar13 + fVar5 * fVar14 + fVar7 * fVar15;
      destinationB->Elements[secondIndex+11] =
           fVar10 * fVar13 + fVar9 * fVar14 + fVar11 * fVar15;
      fVar13 = sourceB->Elements[secondIndex+15];
      destinationB->Elements[secondIndex+12] =
           fVar2 * fVar12 + fVar1 * fVar4 + fVar3 * fVar8;
      fVar14 = sourceB->Elements[secondIndex+17];
      fVar15 = sourceB->Elements[secondIndex+16];
      destinationB->Elements[secondIndex+13] =
           fVar6 * fVar12 + fVar5 * fVar4 + fVar7 * fVar8;
      destinationB->Elements[secondIndex+14] =
           fVar10 * fVar12 + fVar9 * fVar4 + fVar11 * fVar8;
      destinationB->Elements[secondIndex+15] =
           fVar2 * fVar15 + fVar1 * fVar13 + fVar3 * fVar14;
      fVar4 = sourceB->Elements[secondIndex+20];
      fVar8 = sourceB->Elements[secondIndex+18];
      fVar12 = sourceB->Elements[secondIndex+19];
      destinationB->Elements[secondIndex+16] =
           fVar6 * fVar15 + fVar5 * fVar13 + fVar7 * fVar14;
      destinationB->Elements[secondIndex+17] =
           fVar10 * fVar15 + fVar9 * fVar13 + fVar11 * fVar14;
      fVar13 = sourceB->Elements[secondIndex+22];
      destinationB->Elements[secondIndex+18] =
           fVar1 * fVar8 + fVar2 * fVar12 + fVar3 * fVar4;
      fVar14 = sourceB->Elements[secondIndex+23];
      fVar15 = sourceB->Elements[secondIndex+21];
      destinationB->Elements[secondIndex+19] =
           fVar5 * fVar8 + fVar6 * fVar12 + fVar7 * fVar4;
      destinationB->Elements[secondIndex+20] =
           fVar9 * fVar8 + fVar10 * fVar12 + fVar11 * fVar4;
      destinationB->Elements[secondIndex+21] =
           fVar1 * fVar15 + fVar2 * fVar13 + fVar3 * fVar14;
      destinationB->Elements[secondIndex+22] =
           fVar5 * fVar15 + fVar6 * fVar13 + fVar7 * fVar14;
      destinationB->Elements[secondIndex+23] =
           fVar9 * fVar15 + fVar10 * fVar13 + fVar11 * fVar14;
      secondIndex += 0x18;
    } while (secondIndex < 0xc00);
  }
  return;
}
REIMPL_REPLACE(0x140169d30,leaf::Transform_Direction_Tables_PZ);
void Normalize_Vector3_Fast_BP(void* object) {
    auto* self = static_cast<Vector3*>(object);
    const float x = self->X, y = self->Y, z = self->Z;
    const float squared = (x * x + y * y) + z * z;
    if (squared > 0.0f) { // COMISS/JBE skips zero, negative and unordered inputs.
        const auto bits = std::bit_cast<std::int32_t>(squared);
        const auto estimate = std::int32_t{0x5f375a86} - (bits >> 1);
        const float initial = std::bit_cast<float>(estimate);
        const float half = squared * 0.5f; // .rdata 1408007c0
        const float first = (1.5f - ((half * initial) * initial)) * initial;
        const float inverse = (1.5f - ((first * half) * first)) * first; // .rdata 1408007d0
        self->X = x * inverse;
        self->Y = y * inverse;
        self->Z = z * inverse;
    }
}
REIMPL_REPLACE(0x14016f570, Normalize_Vector3_Fast_BP);
void Set_Snapped_Grid_Matrix_WM(void* self,const float* const* matrix){auto* s=static_cast<Grid_Owner_WM*>(self);auto* settings=s->Settings;
 U32 transform[12];std::memcpy(transform,identity,48);
 if(!settings->Enabled){Set_Matrix_And_Enable_SQ(transform);return;}
 const float* m=*matrix;float direction[4]={m[2],m[6],m[10]};Normalize_Vector3_Fast_BP(direction);float position[3]={m[3]-direction[0]*settings->Distance,m[7]-direction[1]*settings->Distance,m[11]-direction[2]*settings->Distance};
 float q=0.5f/settings->Scale;float scaled[3]={q*position[0],q*position[1],q*position[2]};float snapped[3];for(int i=0;i<3;++i){float v=static_cast<float>(_mm_cvttss_si32(_mm_set_ss(scaled[i])))*settings->Scale;snapped[i]=v+v;s->Position[i]=snapped[i];}
 float scale=settings->Scale;s->Position[0]=position[0];s->Position[1]=position[1];s->Position[2]=position[2];for(int i=0;i<3;++i){s->Residual[i]=(scale+scale)*scaled[i]-snapped[i];std::memcpy(&transform[i*4+3],&position[i],4);}Set_Matrix_And_Enable_SQ(transform);std::memcpy(s->Previous,s->Position,12);s->Size[0]=s->Size[1]=s->Size[2]=s->Settings->Scale;
}
REIMPL_REPLACE(0x140165cd0,leaf::Set_Snapped_Grid_Matrix_WM);
void Collect_Particle_Indices_YZ(void* self,float* const* matrix,std::int32_t* output) {
    auto* s=static_cast<Particle_YZ*>(self);
    const float detail=*engine::graphics::Particle_Detail_Field();
    // UCOMISS/JE treats unordered as equal here.
    if(!std::isnan(detail) && !std::isnan(s->Detail) && detail!=s->Detail) Update_Particle_Detail_YR(s->Owner,2);
    if(s->Active>0) {
        const auto* factor=static_cast<float*>(Select_Slot_Address_By_Index_Entry(s->Owner,2));
        float count=static_cast<float>(s->Count)* *factor * *engine::graphics::Particle_Detail_Field();
        std::int32_t rounded=_mm_cvttss_si32(_mm_set_ss(count));
        if(rounded!=INT32_MIN && static_cast<float>(rounded)!=count) {
            rounded+=std::signbit(count)?0:1; count=static_cast<float>(rounded);
        }
        if(_mm_cvttss_si32(_mm_set_ss(count))>0) {
            if(s->Cached) {
                const auto n=(s->Particles.First?static_cast<std::uint32_t>(s->Particles.Last-s->Particles.First):0);
                *output=static_cast<std::int32_t>(n*static_cast<std::uint32_t>(s->Type->IndicesPerParticle));
                s->IndexCount=*output; return;
            }
            Transform_Direction_Tables_PZ(self,matrix); Set_Snapped_Grid_Matrix_WM(self,matrix);
            const auto capacity=static_cast<std::uint64_t>(static_cast<std::int64_t>(s->Count));
            if(capacity>(s->Indices.First?static_cast<std::uint64_t>(s->Indices.End-s->Indices.First):0)) {
                foundation::Reallocate_Qwords(&s->Indices,capacity);
            }
            s->Indices.Last=s->Indices.First;
            const auto kind=s->Type->Kind;
            if(kind<12 && ((0x825u>>kind)&1) && s->Type->Sort) Collect_Particle_Distances_XP(self,*matrix,&s->Indices);
            else Collect_Active_Particle_Indices_CT(self,&s->Indices);
            *output=static_cast<std::int32_t>(static_cast<std::uint32_t>(s->Indices.Last-s->Indices.First)*static_cast<std::uint32_t>(s->Type->IndicesPerParticle));
            s->IndexCount=*output; return;
        }
    }
    *output=0; s->IndexCount=0;
}
REIMPL_REPLACE(0x14015e690,leaf::Collect_Particle_Indices_YZ);

}
