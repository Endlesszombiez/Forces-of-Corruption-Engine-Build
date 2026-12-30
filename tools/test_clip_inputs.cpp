// Standalone MSVC x64 C++20. Link animation_sampling.cpp and animation_math.cpp.
// Storage, registration and unused virtual accessors are stubbed. The reference
// matrix and visibility calls go through the production sampling methods.
#include "game/anim/animation_clip.hpp"
#include "game/anim/clip_inputs.hpp"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <type_traits>
#include <vector>

#include "clip_fixture.hpp"

namespace {
using namespace engine::animation::clip_inputs;
static_assert(std::is_trivially_copyable_v<Track>);
void Check(bool ok,int line) {
    if (ok) return;
    std::fprintf(stderr,"Clip input check failed at line %d\n",line);
    std::abort();
}
#define CHECK(x) Check(bool(x),__LINE__)

constexpr int frames=10;
constexpr unsigned count=2;
struct Expected {
    float matrix[12];
    std::uint8_t visible;
};
struct Packet {
    Track tracks[count];
    Expected expected[count];
    float time;
    bool quantized;
};
using Packets=std::vector<Packet>;

template<class Clip>
void Save(Packets& packets,const Clip& clip,float time) {
    constexpr bool quantized=std::is_same_v<Clip,QuantizedAnimation>;
    CHECK(clip.Track_Count()==count);
    Packet p{};
    p.time=time;
    p.quantized=quantized;
    CHECK(Capture(&clip,quantized,time,count,p.tracks));
    for (unsigned i=0;i<count;++i) {
        auto& expected=p.expected[i];
        clip.Sample_Matrix(i,time,expected.matrix);
        expected.visible=clip.Auxiliary_Enabled(i,time);
    }
    CHECK(p.expected[1].visible==1);
    if (time==frames-1) {
        // Quantized A wraps to key zero for the matrix only. Visibility
        // still reads bit nine. Raw matrix sampling retains the final key.
        CHECK(!p.expected[0].visible);
        CHECK(p.expected[0].matrix[3]==(quantized ? -2.f : 19.f));
    }
    packets.push_back(p);
}

void Verify(const Packets& packets) {
    for (const auto& p:packets) for (unsigned i=0;i<count;++i) {
        float guarded[14];
        std::fill_n(guarded,14,-12345.f);
        std::uint8_t visible=0xff;
        Sample(p.tracks[i],guarded+1,visible);
        CHECK(guarded[0]==-12345.f && guarded[13]==-12345.f);
        const auto& expected=p.expected[i];
        if (visible!=expected.visible || std::memcmp(expected.matrix,guarded+1,sizeof expected.matrix)) {
            std::fprintf(stderr,"Sampling mismatch quantized=%u time=%g track=%u visible=%u expected=%u\n",
                         unsigned(p.quantized),p.time,i,unsigned(visible),unsigned(expected.visible));
            std::abort();
        }
    }
}

void Raw(Packets& packets) {
    RawAnimation clip;
    RawAnimationRecord records[count]{};
    clip.FrameCount=frames;
    clip.FrameRate=30;
    clip.Tracks={nullptr,records,int(count),count};
    float translations[frames][3]{},scales[frames][3]{},rotations[frames][4]{};
    for (int i=0;i<frames;++i) {
        translations[i][0]=float(2*i+1);
        translations[i][1]=float(-i);
        translations[i][2]=0.125f*i;
        scales[i][0]=1.f+i*0.0625f;
        scales[i][1]=-2.f;
        scales[i][2]=0.5f;
        rotations[i][1]=i%2 ? -0.6f : 0.f;
        rotations[i][3]=i%2 ? -0.8f : 1.f;
    }
    std::uint8_t bits[]{0x81,0x01};
    records[0].Aux70={frames,0,bits};
    records[0].Samples[0]={0,translations,frames,frames};
    records[0].Samples[1]={0,scales,frames,frames};
    records[0].Samples[2]={0,rotations,frames,frames};
    // A constant raw quaternion is copied without nlerp normalization.
    float position[]{-5.f,7.f,2.f},scale[]{3.f,-1.f,0.5f},rotation[]{0.6f,0.f,0.f,-0.8f};
    records[1].Samples[0]={0,position,1,1};
    records[1].Samples[1]={0,scale,1,1};
    records[1].Samples[2]={0,rotation,1,1};
    for (float t:{-1.5f,-0.25f,0.f,0.375f,1.f,1.75f,7.5f,8.f,8.75f,9.f,10.5f,27.f}) Save(packets,clip,t);
    Track scratch[count]{};
    auto reject=[&] { CHECK(!Capture(&clip,false,8.f,count,scratch)); };
    CHECK(!Capture(&clip,false,std::numeric_limits<float>::infinity(),count,scratch));
    CHECK(!Capture(&clip,false,0.f,count-1,scratch));
    for (auto& s:records[0].Samples) {
        auto original=s;
        s.Backing=nullptr;
        reject();
        s=original;
        s.Flags=frames-1;
        reject();
        s=original;
        s.Count=0;
        reject();
        s=original;
    }
    rotation[2]=std::numeric_limits<float>::quiet_NaN();
    reject(); // Bad final track must invalidate a valid prefix.
    rotation[2]=0;
    records[0].Aux70.Data=nullptr;
    reject();
    records[0].Aux70={8,0,bits};
    reject();
    records[0].Aux70={};
    // Check mixed constant and animated channel decisions independently.
    records[0].Samples[1].Count=1;
    Save(packets,clip,2.25f);
    clip.FrameCount=1;
    for (auto& s:records[0].Samples) s.Count=s.Flags=1;
    Save(packets,clip,0.f);
    bits[0]=bits[1]=0;
    std::memset(translations,0,sizeof translations);
    std::memset(scales,0,sizeof scales);
    std::memset(rotations,0,sizeof rotations);
    position[0]=rotation[0]=scale[0]=0;
    Verify(packets);
}

void Quantized(Packets& packets) {
    QuantizedAnimation clip;
    QuantizedAnimationRecord records[count]{};
    clip.FrameCount=frames;
    clip.FrameRate=30;
    clip.RecordBegin=records;
    clip.RecordEnd=clip.RecordCap=records+count;
    clip.RotationStride=8;
    clip.TranslationStride=6;
    clip.RotationWords.resize(frames*8,1234);
    clip.TranslationWords.resize(frames*6,5678);
    auto& track=records[0];
    track.ScaleIndex=0xffff;
    track.RotationIndex=4;
    track.TranslationIndex=3;
    track.Offset28[0]=-2.f;
    track.Offset28[1]=17.f;
    track.Offset28[2]=3.f;
    track.Scale34[0]=0.25f;
    track.Scale34[1]=-0.125f;
    track.Scale34[2]=0.03125f;
    for (int i=0;i<frames;++i) {
        auto* q=clip.RotationWords.data()+i*8+4;
        q[0]=0;
        q[1]=i%2 ? std::uint16_t(-19660) : 0;
        q[2]=0;
        q[3]=i%2 ? std::uint16_t(-26214) : 32767;
        auto* xyz=clip.TranslationWords.data()+i*6+3;
        xyz[0]=std::uint16_t(12*i);
        xyz[1]=std::uint16_t(65535-i);
        xyz[2]=std::uint16_t(35000+i);
    }
    std::uint8_t bits[]{0x81,0x01};
    track.Aux68={frames,0,bits};
    auto& fixed=records[1];
    fixed.ScaleIndex=fixed.RotationIndex=fixed.TranslationIndex=0xffff;
    fixed.DefaultRotation[0]=std::uint16_t(-19660);
    fixed.DefaultRotation[3]=26214;
    fixed.Offset28[0]=15.f;
    fixed.Offset28[2]=-0.25f;
    for (float t:{-1.5f,-0.25f,0.f,0.375f,1.f,1.75f,7.5f,8.f,8.75f,9.f,10.5f,27.f}) Save(packets,clip,t);
    Track scratch[count]{};
    auto reject=[&] { CHECK(!Capture(&clip,true,8.f,count,scratch)); };
    CHECK(!Capture(&clip,true,std::numeric_limits<float>::quiet_NaN(),count,scratch));
    clip.RecordCap=records+1;
    reject();
    clip.RecordCap=clip.RecordEnd;
    fixed.Offset28[1]=std::numeric_limits<float>::infinity();
    reject();
    fixed.Offset28[1]=0;
    track.RotationIndex=5;
    reject();
    track.RotationIndex=4;
    track.TranslationIndex=4;
    reject();
    track.TranslationIndex=3;
    // At exactly key eight the second sample reads the last word in each table.
    clip.RotationWords.pop_back();
    reject();
    clip.RotationWords.push_back(0);
    clip.TranslationWords.pop_back();
    reject();
    clip.TranslationWords.push_back(0);
    clip.RotationStride=-1;
    reject();
    clip.RotationStride=8;
    track.Aux68={frames,0,nullptr};
    reject();
    track.Aux68={};
    fixed.Scale34[0]=0.125f;
    fixed.TranslationIndex=3;
    Save(packets,clip,2.25f);
    fixed.TranslationIndex=0xffff;
    clip.FrameCount=1;
    clip.RotationWords.resize(8);
    clip.TranslationWords.resize(6);
    Save(packets,clip,0.f);
    bits[0]=bits[1]=0;
    std::fill(clip.RotationWords.begin(),clip.RotationWords.end(),0);
    std::fill(clip.TranslationWords.begin(),clip.TranslationWords.end(),0);
    fixed.DefaultRotation[0]=0;
    fixed.Offset28[0]=0;
    Verify(packets);
}
}

int main() {
    Packets packets;
    Raw(packets);
    Quantized(packets);
    // Both clips and all backing arrays are gone. Consume only copied tracks.
    const auto copy=packets;
    packets.clear();
    Verify(copy);
    std::printf("Verified %zu owned raw and quantized track samples against native matrices and visibility\n",
                copy.size()*count);
}
