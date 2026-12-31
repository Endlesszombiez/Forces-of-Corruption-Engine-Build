#include "shader_packet.hpp"
#include "irradiance.hpp"
#include "scene_lights.hpp"
#include "vulkan_display.hpp"
#include "graphics_detail.hpp"
#include "render_state.hpp"
#include "transform_state.hpp"
#include "game/anim/matrix_math.hpp"
#include "game/leaf/leaf_fu/leaf_api_fu.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstring>
#include <xmmintrin.h>
namespace engine::graphics {
namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
std::uint8_t basis_dirty=1,combined_dirty=1,fill_dirty=1;
float shadow_distance=200.0f;
__declspec(noinline) float Ordered_Add_CH(float left, float right) {
    return _mm_cvtss_f32(_mm_add_ss(_mm_set_ss(left), _mm_set_ss(right)));
}
__declspec(noinline) float Ordered_Sub_CH(float left, float right) {
    return _mm_cvtss_f32(_mm_sub_ss(_mm_set_ss(left), _mm_set_ss(right)));
}
__declspec(noinline) float Ordered_Mul_CH(float left, float right) {
    return _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(left), _mm_set_ss(right)));
}
struct Vec3 { float X, Y, Z; };
FIELD(Vec3, X, 0); FIELD(Vec3, Y, 4); FIELD(Vec3, Z, 8);
static_assert(sizeof(Vec3) == 12);
struct Matrix34 { float M[3][4]; };
struct Matrix44 { float M[4][4]; };
FIELD(Matrix34, M, 0); FIELD(Matrix44, M, 0);
static_assert(sizeof(Matrix34) == 0x30); static_assert(sizeof(Matrix44) == 0x40);
void Identity(Matrix44& m) {
    for (int r = 0; r != 4; ++r) for (int c = 0; c != 4; ++c) m.M[r][c] = r == c ? 1.0f : 0.0f;
}
void Transpose(const Matrix44& source, Matrix44& dest) {
    for (int r = 0; r != 4; ++r) for (int c = 0; c != 4; ++c) dest.M[r][c] = source.M[c][r];
}
// alLightContext data, identified by its chunk 0x2441001 saver and SH use.
struct Float4 { float X, Y, Z, W; };
FIELD(Float4, X, 0); FIELD(Float4, Y, 4); FIELD(Float4, Z, 8); FIELD(Float4, W, 12);
// Shader staging region: offsets established by 140195bd0 and 1401971b0.
struct LightingGlobals {
    Vec3 Specular[3];
    std::uint8_t Gap7c[4];
    Float4 Ambient;
    std::uint8_t Gap90[0x28];
    Float4 WeightedColors[3];
    Float4 DirectionVectors[3];
    std::uint8_t Gap118[0x30];
    Vec3 Directions[3];
    std::uint8_t Gap16c[0x94];
    Matrix44 CombinedMatrices[3];
    float CombinedCoefficients[27];
    std::uint8_t Gap32c[0x34];
    Vec3 AmbientCopy;
    std::uint8_t Gap36c[0x4c];
    Float4 WeightedSpecular[3];
    Vec3 Colors[3];
    std::uint8_t Gap40c[4];
    Matrix44 BaseMatrices[3];
    std::uint8_t Gap4d0[0x10];
    float BaseCoefficients[27];
    std::uint8_t Gap54c[4];
    float Weights[3];
};
FIELD(LightingGlobals, Specular, 0); FIELD(LightingGlobals, Ambient, 0x28);
FIELD(LightingGlobals, WeightedColors, 0x60); FIELD(LightingGlobals, DirectionVectors, 0x90);
FIELD(LightingGlobals, Directions, 0xf0); FIELD(LightingGlobals, CombinedMatrices, 0x1a8);
FIELD(LightingGlobals, CombinedCoefficients, 0x268); FIELD(LightingGlobals, AmbientCopy, 0x308);
FIELD(LightingGlobals, WeightedSpecular, 0x360); FIELD(LightingGlobals, Colors, 0x390);
FIELD(LightingGlobals, BaseMatrices, 0x3b8); FIELD(LightingGlobals, BaseCoefficients, 0x488);
FIELD(LightingGlobals, Weights, 0x4f8);
LightingGlobals* Lighting() { return engine::graphics::Lighting_Field<LightingGlobals,0x140a70058>(); }
void Build_Matrices(const float* coefficients, Matrix44* stored) {
    Matrix44 red, green, blue;
    SH_Irradiance_Matrices(coefficients, &red.M[0][0], &green.M[0][0], &blue.M[0][0]);
    Transpose(red, stored[0]); Transpose(green, stored[1]); Transpose(blue, stored[2]);
}
void Update_Combined() {
    auto* dirty = Combined_Irradiance_Dirty_Storage();
    if (!*dirty) return;
    *dirty = 0;
    Accumulate_Staged_SH_Irradiance();
    auto* g = Lighting();
    // Only cache the numerical result. Staging, dirty flags and light
    // selection have already run in the recovered order on the owner.
    if (auto* frame=shader_jobs::active) {
        shader_jobs::Light_Input input;
        std::memcpy(input.coefficients,g->BaseCoefficients,sizeof input.coefficients);
        std::memcpy(input.direction,g->Directions,sizeof input.direction);
        std::memcpy(input.color,g->Colors,sizeof input.color);
        input.weight=g->Weights[0];
        shader_jobs::Light_Result prepared;
        auto reference=[&]() noexcept {
            std::memcpy(prepared.coefficients,input.coefficients,sizeof input.coefficients);
            Accumulate_SH_Irradiance(prepared.coefficients,input.direction,input.color,input.weight);
            Matrix44 matrices[3];
            Build_Matrices(prepared.coefficients,matrices);
            std::memcpy(prepared.matrices,matrices,sizeof matrices);
        };
        if (frame->Resolve({shader_jobs::Op::Combined,&input},&prepared,reference)) {
            std::memcpy(g->CombinedCoefficients,prepared.coefficients,sizeof prepared.coefficients);
            std::memcpy(g->CombinedMatrices,prepared.matrices,sizeof prepared.matrices);
            return;
        }
    }
    std::memcpy(g->CombinedCoefficients, g->BaseCoefficients, 24 * sizeof(float));
    g->CombinedCoefficients[24] = g->BaseCoefficients[24];
    g->CombinedCoefficients[26] = g->BaseCoefficients[26];
    g->CombinedCoefficients[25] = g->BaseCoefficients[25];
    Accumulate_SH_Irradiance(g->CombinedCoefficients, &g->Directions[0].X, &g->Colors[0].X, g->Weights[0]);
    Build_Matrices(g->CombinedCoefficients, g->CombinedMatrices);
}

#undef FIELD
}
std::uint8_t* Basis_Dirty_Storage() noexcept{return &basis_dirty;}
std::uint8_t* Combined_Irradiance_Dirty_Storage() noexcept{return &combined_dirty;}
std::uint8_t* Fill_Irradiance_Dirty_Storage() noexcept{return &fill_dirty;}
float* Shadow_Distance_Storage() noexcept{return &shadow_distance;}
float Shadow_Distance() noexcept{return shadow_distance;}
void SH_Irradiance_Matrices(const float* coefficients, float* red, float* green, float* blue) {
    float* matrices[] = { red, green, blue };
    // Original name unknown. Nine RGB spherical-harmonic coefficients produce
    // one 4x4 quadratic irradiance matrix per channel. Keep each load/store order.
    // .rdata854f68=3f0bd89d,854f58=3e7a2a2c,854f70=3f723897.
    constexpr float c1 = 0.546274f, c2 = 0.2443015f, c3 = 0.946176f;
    // .rdata854f5c=3e906ec1,854f60=3ea17b0f.
    constexpr float c4 = 0.282095f, c5 = 0.315392f;
    for (int channel = 0; channel < 3; ++channel) {
        const float* c = coefficients + channel;
        float* m = matrices[channel];
        m[0] = c[24]*c1; m[1] = c[12]*c1; m[2] = c[21]*c1; m[3] = c[9]*c2;
        m[4] = c[12]*c1; m[5] = c[24]*-c1; m[6] = c[15]*c1; m[7] = c[3]*c2;
        m[8] = c[21]*c1; m[9] = c[15]*c1; m[10] = c[18]*c3; m[11] = c[6]*c2;
        m[12] = c[9]*c2; m[13] = c[3]*c2; m[14] = c[6]*c2;
        m[15] = c[0]*c4 - c[18]*c5;
    }
}
void Accumulate_SH_Irradiance(float* coefficients, const float* direction, const float* color, float weight)
{
  float basisA;
  float basisB;
  float red;
  float green;
  
  red = Ordered_Mul_CH(weight, color[0]);
  green = Ordered_Mul_CH(weight, color[1]);
  weight = Ordered_Mul_CH(weight, color[2]);
  *coefficients = Ordered_Add_CH(Ordered_Mul_CH(Ordered_Mul_CH(red, 0.282095f), 3.141593f), coefficients[0]);
  coefficients[1] = Ordered_Add_CH(Ordered_Mul_CH(Ordered_Mul_CH(green, 0.282095f), 3.141593f), coefficients[1]);
  coefficients[2] = Ordered_Add_CH(Ordered_Mul_CH(Ordered_Mul_CH(weight, 0.282095f), 3.141593f), coefficients[2]);
  basisB = direction[1];
  coefficients[3] = Ordered_Add_CH(Ordered_Mul_CH(Ordered_Mul_CH(Ordered_Mul_CH(red, 0.488603f), 2.094395f), basisB), coefficients[3]);
  coefficients[5] = Ordered_Add_CH(Ordered_Mul_CH(Ordered_Mul_CH(Ordered_Mul_CH(weight, 0.488603f), 2.094395f), basisB), coefficients[5]);
  coefficients[4] = Ordered_Add_CH(Ordered_Mul_CH(Ordered_Mul_CH(Ordered_Mul_CH(green, 0.488603f), 2.094395f), basisB), coefficients[4]);
  basisB = direction[2];
  coefficients[6] = Ordered_Add_CH(Ordered_Mul_CH(Ordered_Mul_CH(Ordered_Mul_CH(red, 0.488603f), 2.094395f), basisB), coefficients[6]);
  coefficients[8] = Ordered_Add_CH(Ordered_Mul_CH(Ordered_Mul_CH(Ordered_Mul_CH(weight, 0.488603f), 2.094395f), basisB), coefficients[8]);
  coefficients[7] = Ordered_Add_CH(Ordered_Mul_CH(Ordered_Mul_CH(Ordered_Mul_CH(green, 0.488603f), 2.094395f), basisB), coefficients[7]);
  basisB = *direction;
  coefficients[9] = Ordered_Add_CH(Ordered_Mul_CH(Ordered_Mul_CH(Ordered_Mul_CH(red, 0.488603f), 2.094395f), basisB), coefficients[9]);
  coefficients[0xb] = Ordered_Add_CH(Ordered_Mul_CH(Ordered_Mul_CH(Ordered_Mul_CH(weight, 0.488603f), 2.094395f), basisB), coefficients[0xb]);
  coefficients[10] = Ordered_Add_CH(Ordered_Mul_CH(Ordered_Mul_CH(Ordered_Mul_CH(green, 0.488603f), 2.094395f), basisB), coefficients[10]);
  basisB = direction[1];
  basisA = *direction;
  coefficients[0xd] = Ordered_Add_CH(Ordered_Mul_CH(Ordered_Mul_CH(Ordered_Mul_CH(Ordered_Mul_CH(green, 1.092548f), 0.785398f), basisB), basisA), coefficients[0xd]);
  coefficients[0xe] = Ordered_Add_CH(Ordered_Mul_CH(Ordered_Mul_CH(Ordered_Mul_CH(Ordered_Mul_CH(weight, 1.092548f), 0.785398f), basisB), basisA), coefficients[0xe]);
  coefficients[0xc] = Ordered_Add_CH(Ordered_Mul_CH(basisA, Ordered_Mul_CH(Ordered_Mul_CH(Ordered_Mul_CH(red, 1.092548f), 0.785398f), basisB)), coefficients[0xc]);
  basisB = direction[2];
  basisA = direction[1];
  coefficients[0x10] = Ordered_Add_CH(Ordered_Mul_CH(Ordered_Mul_CH(Ordered_Mul_CH(Ordered_Mul_CH(green, 1.092548f), 0.785398f), basisB), basisA), coefficients[0x10]);
  coefficients[0x11] = Ordered_Add_CH(Ordered_Mul_CH(Ordered_Mul_CH(Ordered_Mul_CH(Ordered_Mul_CH(weight, 1.092548f), 0.785398f), basisB), basisA), coefficients[0x11]);
  coefficients[0xf] = Ordered_Add_CH(Ordered_Mul_CH(basisA, Ordered_Mul_CH(basisB, Ordered_Mul_CH(Ordered_Mul_CH(red, 1.092548f), 0.785398f))), coefficients[0xf]);
  basisB = Ordered_Sub_CH(Ordered_Mul_CH(Ordered_Mul_CH(direction[2], 3.0f), direction[2]), 1.0f);
  coefficients[0x13] = Ordered_Add_CH(Ordered_Mul_CH(Ordered_Mul_CH(Ordered_Mul_CH(green, 0.315392f), 0.785398f), basisB), coefficients[0x13]);
  coefficients[0x14] = Ordered_Add_CH(Ordered_Mul_CH(Ordered_Mul_CH(Ordered_Mul_CH(weight, 0.315392f), 0.785398f), basisB), coefficients[0x14]);
  coefficients[0x12] = Ordered_Add_CH(Ordered_Mul_CH(basisB, Ordered_Mul_CH(Ordered_Mul_CH(red, 0.315392f), 0.785398f)), coefficients[0x12]);
  basisB = *direction;
  basisA = direction[2];
  coefficients[0x17] = Ordered_Add_CH(Ordered_Mul_CH(Ordered_Mul_CH(Ordered_Mul_CH(Ordered_Mul_CH(weight, 1.092548f), 0.785398f), basisB), basisA), coefficients[0x17]);
  coefficients[0x16] = Ordered_Add_CH(Ordered_Mul_CH(Ordered_Mul_CH(Ordered_Mul_CH(Ordered_Mul_CH(green, 1.092548f), 0.785398f), basisB), basisA), coefficients[0x16]);
  coefficients[0x15] = Ordered_Add_CH(Ordered_Mul_CH(basisA, Ordered_Mul_CH(basisB, Ordered_Mul_CH(Ordered_Mul_CH(red, 1.092548f), 0.785398f))), coefficients[0x15]);
  basisB = Ordered_Sub_CH(Ordered_Mul_CH(direction[0], direction[0]), Ordered_Mul_CH(direction[1], direction[1]));
  coefficients[0x1a] = Ordered_Add_CH(Ordered_Mul_CH(Ordered_Mul_CH(Ordered_Mul_CH(weight, 0.546274f), 0.785398f), basisB), coefficients[0x1a]);
  coefficients[0x19] = Ordered_Add_CH(Ordered_Mul_CH(Ordered_Mul_CH(Ordered_Mul_CH(green, 0.546274f), 0.785398f), basisB), coefficients[0x19]);
  coefficients[0x18] = Ordered_Add_CH(Ordered_Mul_CH(basisB, Ordered_Mul_CH(Ordered_Mul_CH(red, 0.546274f), 0.785398f)), coefficients[0x18]);
  return;
}
void Stage_Light_Context(const void* self) {
    const auto* source = static_cast<const Light_Context*>(self); auto* g = Lighting();
    g->AmbientCopy.X = source->Ambient.X;
    g->AmbientCopy.Y = source->Ambient.Y;
    g->AmbientCopy.Z = source->Ambient.Z;
    g->Ambient.X = source->Ambient.X;
    g->Ambient.Y = source->Ambient.Y;
    g->Ambient.Z = source->Ambient.Z;
    g->Ambient.W = 1.0f;
    for (int i = 0; i != 3; ++i) {
        g->Directions[i].X = source->Directions[i].X;
        g->Directions[i].Y = source->Directions[i].Y;
        g->Directions[i].Z = source->Directions[i].Z;
        const float cr = source->Colors[i].X; g->Colors[i].X = cr;
        const float cg = source->Colors[i].Y; g->Colors[i].Y = cg;
        const float cb = source->Colors[i].Z; g->Colors[i].Z = cb;
        const float sr = source->Specular[i].X; g->Specular[i].X = sr;
        const float sg = source->Specular[i].Y; g->Specular[i].Y = sg;
        const float sb = source->Specular[i].Z; g->Specular[i].Z = sb;
        // A small increase to the key light separates surface normals from
        // ambient fill without changing authored colors or stored light data.
        const float weight = i==0 && Enhanced_Lighting() && !Reduced_Graphics()
            ? source->Weights[i]*1.08f : source->Weights[i];
        g->Weights[i] = weight;
        g->DirectionVectors[i].X = source->Directions[i].X;
        g->DirectionVectors[i].Y = source->Directions[i].Y;
        g->DirectionVectors[i].Z = source->Directions[i].Z;
        g->DirectionVectors[i].W = 0;
        g->WeightedColors[i].W = 1.0f; g->WeightedSpecular[i].W = 0;
        g->WeightedColors[i].X = cr * weight;
        g->WeightedColors[i].Y = cg * weight;
        g->WeightedColors[i].Z = cb * weight;
        const float twice = weight + weight;
        // The first light multiplies weight first; the remaining lights multiply specular first.
        if (i == 0) {
            g->WeightedSpecular[i].Y = twice * sg;
            g->WeightedSpecular[i].X = twice * sr;
            g->WeightedSpecular[i].Z = twice * sb;
        } else {
            g->WeightedSpecular[i].X = sr * twice;
            g->WeightedSpecular[i].Y = sg * twice;
            g->WeightedSpecular[i].Z = sb * twice;
        }
    }
    for (int i = 0; i != 27; ++i) g->BaseCoefficients[i] = source->Coefficients[i];
    auto* frame=scene_lights::active;
    if (!frame || shader_jobs::active || source!=&frame->data.light ||
        !frame->data.Apply(g->BaseCoefficients,g->BaseMatrices))
        Build_Matrices(g->BaseCoefficients,g->BaseMatrices);
    *Basis_Dirty_Storage() = 1;
    *Combined_Irradiance_Dirty_Storage() = 1;
}
void Store_Matrices(const float* coefficients,float* stored) {
    float matrices[3][16];SH_Irradiance_Matrices(coefficients,matrices[0],matrices[1],matrices[2]);
    for(unsigned s=0;s<3;++s)for(unsigned row=0;row<4;++row)for(unsigned col=0;col<4;++col)stored[s*16+col*4+row]=matrices[s][row*4+col];
}
void Stage_SH_Irradiance(const float* coefficients) {
    auto* staged=Lighting_Field<float,0x140a704e0>();std::memcpy(staged,coefficients,27*sizeof(float));
    auto* output=Lighting_Field<float,0x140a70410>();
    auto serial=[&]() noexcept { Store_Matrices(staged,output); };
    auto* frame=shader_jobs::active;
    if (frame) {
        if (!frame->Resolve({shader_jobs::Op::Irradiance,staged},output,serial)) serial();
    } else if (!scene_lights::active || !scene_lights::active->Resolve(staged,output)) serial();
    combined_dirty=1;
}
void Accumulate_Staged_SH_Irradiance() {
    if(!fill_dirty)return;fill_dirty=0;
    auto* staged=Lighting_Field<float,0x140a704e0>();std::memset(staged,0,27*sizeof(float));
    auto* ambient=Lighting_Field<float,0x140a70360>();constexpr float scale=1.0f/0.2820949852466583f;
    for(unsigned i=0;i<3;++i)staged[i]=ambient[i]*scale+staged[i];
    const auto* weights=Lighting_Field<float,0x140a70554>();
    for(unsigned k=0;k<2;++k)Accumulate_SH_Irradiance(staged,Lighting_Field<float,0x140a70154>()+3*k,Lighting_Field<float,0x140a703f4>()+3*k,weights[k]);
    Store_Matrices(staged,Lighting_Field<float,0x140a70410>());
}
void Update_Combined_Irradiance(){Update_Combined();}
void* Combined_Irradiance(){Update_Combined();return Lighting()->CombinedMatrices;}
void* Fill_Irradiance(){Accumulate_Staged_SH_Irradiance();return Lighting_Field<void,0x140a70410>();}
void* Transformed_Light_Basis(bool inverse,std::int32_t index) {
    auto* dirty=inverse?Inverse_Basis_Dirty_Field():Basis_Dirty_Storage();
    auto* basis=inverse?Lighting_Field<float,0x140a70388>():Lighting_Field<float,0x140a70330>();
    if(*dirty) {
        const auto* matrix=inverse?leaf::Get_Lazy_Inverse_Matrix():Transform_Field<void,0x384>();
        for(unsigned i=0;i<3;++i) {
            auto* out=basis+4*i;engine::math::Vector4_Transform(out,Lighting_Field<float,0x140a700e8>()+4*i,matrix);
            const auto length=std::sqrt(((out[0]*out[0]+out[1]*out[1])+out[2]*out[2])+out[3]*out[3]);
            if(length==0)std::memset(out,0,16);else for(unsigned k=0;k<4;++k)out[k]/=length;
        }
        *dirty=0;
    }
    return basis+index*4;
}
void Evaluate_Wind_Vector(void* self,const float* input,float* output) {
    const auto* fields=reinterpret_cast<const float*>(static_cast<const std::byte*>(self)+0x1a8);
    constexpr float two_pi=6.2831854820251465f;
    auto sine=[](float x){return (std::bit_cast<std::uint32_t>(x)&0x7f800000u)>0x1d000000u?std::sin(x):x;};
    const float inverse_rate=1.0f/fields[5];
    const float a=sine((input[0]*two_pi)*inverse_rate),b=sine((input[1]*two_pi)*inverse_rate);
    const float c=sine((fields[0]*two_pi)/fields[4]+((a*two_pi)*b));const float d=c+1.0f;
    output[0]=(d*fields[1])*0.5f;output[1]=(fields[2]*0.5f)*d;output[2]=(fields[3]*0.5f)*d;
}
}

#include "core/hook.hpp"
REIMPL_REPLACE(0x140196980,engine::graphics::Shadow_Distance);
