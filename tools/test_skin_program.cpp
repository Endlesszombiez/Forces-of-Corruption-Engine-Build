// Standalone C++20. Exercise the actual tape representation without D3D.
#include "game/render/skin_program.hpp"
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {
using engine::graphics::skin_program::Program;
using Registers=std::array<float,255*4+2>;

void Check(bool ok,int line) {
    if (ok) return;
    std::fprintf(stderr,"Skin register regression at line %d\n",line);
    std::abort();
}
#define CHECK(test) Check(bool(test),__LINE__)

struct Packet {
    Program program{};
    Registers storage,expected;
    unsigned low;
};

Packet Capture(bool in_place,bool maximum) {
    // All original arrays die on return. The packet must remain self-contained.
    float rows[256][12];
    for (unsigned i=0;i<256;++i)
        for (unsigned j=0;j<12;++j) rows[i][j]=float(16*i+j)+0.25f;
    rows[0][7]=-0.f;
    const std::uint32_t payload=0x7fc01234u;
    std::memcpy(&rows[255][8],&payload,sizeof payload);
    int indices[85]={3,0,3,255,0,3,1};
    constexpr int ascending[]={0,1,3,255};
    constexpr unsigned order[]={2,0,2,3,0,2,1};
    const unsigned count=maximum ? 85 : 7;
    const unsigned unique=maximum ? count : 4;
    if (maximum)
        for (unsigned i=0;i<count;++i) indices[i]=255-int(3*i);

    Packet packet{};
    packet.low=maximum ? 255 : 29;
    for (unsigned i=0;i<packet.expected.size();++i) packet.expected[i]=-float(i+1);
    auto* effective=packet.expected.data()+1;
    for (unsigned i=0;i<count;++i) std::memcpy(effective+12*i,rows[indices[i]],48);
    packet.storage=packet.expected;
    auto* storage=packet.storage.data()+1;
    if (!in_place) std::memset(storage,0,48*count);
    auto& program=packet.program;
    CHECK(program.Pack(rows,256,indices,count,in_place ? storage : effective,packet.low,storage));
    CHECK(program.count==count && program.unique==unique && program.roots==(maximum ? 0u : 2u));
    for (unsigned i=0;i<count;++i) CHECK(program.order[i]==(maximum ? count-1-i : order[i]));
    for (unsigned i=0;i<unique;++i) {
        const int source=maximum ? indices[count-1-i] : ascending[i];
        CHECK(!std::memcmp(storage+12*i,rows[source],48));
    }
    // The native register suffix includes unrelated material constants.
    CHECK(packet.storage.front()==packet.expected.front());
    CHECK(!std::memcmp(storage+12*count,effective+12*count,
                       (packet.storage.size()-1-12*count)*sizeof(float)));
    return packet;
}

void Replay(const Packet& packet) {
    Registers output;
    output.fill(12345.f);
    const auto before=output;
    const auto* storage=packet.storage.data()+1;
    const auto& program=packet.program;
    CHECK(program.Expand(storage,packet.low,output.data()+1));
    const unsigned floats=12*program.count;
    CHECK(!std::memcmp(output.data()+1,packet.expected.data()+1,floats*sizeof(float)));
    CHECK(output.front()==before.front());
    CHECK(!std::memcmp(output.data()+1+floats,before.data()+1+floats,
                       (output.size()-1-floats)*sizeof(float)));

    CHECK(!program.Expand(nullptr,packet.low,output.data()+1));
    CHECK(!program.Expand(storage,packet.low,nullptr));
    CHECK(!program.Expand(storage,3*program.count-1,output.data()+1));
    CHECK(!program.Expand(storage,256,output.data()+1));
    auto overlap=packet.storage;
    CHECK(!program.Expand(overlap.data()+1,packet.low,overlap.data()+1));
    CHECK(!program.Expand(overlap.data()+1,packet.low,overlap.data()+2));
    CHECK(!std::memcmp(overlap.data(),packet.storage.data(),sizeof overlap));
    auto bad=program;
    bad.order[bad.count-1]=static_cast<std::uint8_t>(bad.unique);
    CHECK(!bad.Expand(storage,packet.low,output.data()+1));
    bad=program;
    bad.unique=0;
    CHECK(!bad.Expand(storage,packet.low,output.data()+1));
    bad=program;
    bad.count=86;
    CHECK(!bad.Expand(storage,packet.low,output.data()+1));
}

void Rejections() {
    float rows[2][12]{};
    rows[1][0]=1.f;
    rows[0][11]=-0.f;
    int indices[86]={1,1,0};
    Registers effective{},storage;
    auto* data=effective.data()+1;
    for (unsigned i=0;i<3;++i) std::memcpy(data+12*i,rows[indices[i]],48);
    storage.fill(17.f);
    auto reject=[&](const float (*source)[12],unsigned n,const int* list,unsigned size,
                    const float* constants,unsigned low) {
        Program program{};
        const auto before=storage;
        CHECK(!program.Pack(source,n,list,size,constants,low,storage.data()+1));
        CHECK(!std::memcmp(storage.data(),before.data(),sizeof storage));
    };
    reject(nullptr,2,indices,3,data,9);
    reject(rows,0,indices,3,data,9);
    reject(rows,257,indices,3,data,9);
    reject(rows,2,nullptr,3,data,9);
    reject(rows,2,indices,0,data,9);
    reject(rows,2,indices,86,data,255);
    reject(rows,2,indices,3,nullptr,9);
    reject(rows,2,indices,3,data,8);
    reject(rows,2,indices,3,data,256);
    Program program{};
    CHECK(!program.Pack(rows,2,indices,3,data,9,nullptr));
    const auto original=effective;
    CHECK(!program.Pack(rows,2,indices,3,data,9,data+1));
    CHECK(!program.Pack(rows,2,indices,3,data,9,data-1));
    CHECK(!std::memcmp(original.data(),effective.data(),sizeof effective));
    for (int invalid:{-1,2}) {
        indices[2]=invalid;
        reject(rows,2,indices,3,data,9);
    }
    indices[2]=0;
    data[35]=0.f; // Only the last sign bit differs. Reject before compacting anything.
    reject(rows,2,indices,3,data,9);
    storage=effective;
    reject(rows,2,indices,3,storage.data()+1,9);
    data[35]=-0.f;
    data[12]=4.f; // A later material write replaced the second occurrence.
    reject(rows,2,indices,3,data,9);

    std::memcpy(data,rows[0],48);
    indices[0]=0;
    CHECK(program.Pack(rows,1,indices,1,data,3,storage.data()+1));
    CHECK(program.count==1 && program.unique==1 && program.order[0]==0 && program.roots==1);
    CHECK(!std::memcmp(storage.data()+1,rows[0],48));
}
}

int main() {
    Rejections();
    for (bool maximum:{false,true})
        for (bool in_place:{false,true}) Replay(Capture(in_place,maximum));
    std::puts("PASS skin program native prefixes, compaction, lifetime, bounds and rejection");
}
