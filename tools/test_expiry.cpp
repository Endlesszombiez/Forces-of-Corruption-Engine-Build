#include "game/gameobject/expiry.hpp"
#include <array>
#include <cstdio>
#include <random>
struct Record {
    std::uint32_t State,Expiry;
    unsigned char Data[8],ObjectKey[32];
};
static void Clear(unsigned char* key) {
    std::memset(key,0xff,4);
    std::memset(key+8,0,20);
}
int main() {
    std::mt19937 random(2026);
    for (unsigned i=0;i<50000;++i) {
        std::array<Record,128> a;
        for (auto& item:a) {
            for (auto& byte:item.ObjectKey) byte=static_cast<unsigned char>(random());
            for (auto& byte:item.Data) byte=static_cast<unsigned char>(random());
            item.State=random();
            item.Expiry=random()%20;
        }
        auto b=a;
        unsigned n=i%129;
        auto cutoff=i%23==22 ? 0xffffffffu : i%23;
        auto* end=engine::gameobject::Compact_Expired(b.data(),b.data()+n,cutoff,Clear);
        for (unsigned j=0;j<n;) {
            if (a[j].Expiry>=cutoff) {++j;continue;}
            --n;
            std::memmove(&a[j],a.data()+j+1,(n-j)*sizeof(Record));
            Clear(a[n].ObjectKey);
        }
        if (b.data()+n!=end || std::memcmp(a.data(),b.data(),sizeof a)) return 1;
    }
    std::puts("Matched 50000 expiry arrays including vacated record storage");
}
