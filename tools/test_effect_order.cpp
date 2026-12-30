// Standalone x64 differential test. Link render/task_sort.cpp with /O2 /Ob1.
#include "game/render/effect_order.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <cstdio>
#include <random>
#include <vector>

namespace reimpl { Registrar::Registrar(Replacement&) noexcept {} }

namespace {
using namespace engine::graphics;
using namespace engine::graphics::effect_order;
struct Group {
    std::vector<SortKey> keys;
    std::vector<SortObject> objects;
    std::vector<void*> input;
    explicit Group(unsigned n) : keys(n),objects(n),input(n) {
        for (unsigned i=0;i<n;++i) {
            objects[i].Type=&keys[i];
            input[i]=&objects[i];
        }
    }
    std::vector<void*> Native() const {
        auto out=input;
        Sort_Object_Keys(out.data(),out.data()+out.size(),out.size(),0);
        return out;
    }
};

int Compare(unsigned n,unsigned mode,std::mt19937& rng) {
    Page page;
    Group view(n);
    {
        Group source(n);
        for (unsigned i=0;i<n;++i) {
            const unsigned key=mode==0 ? i : mode==1 ? n-i : mode==2 ? 0xffffffffu :
                mode==3 ? rng() : rng()%5;
            source.keys[i].Key=view.keys[i].Key=key;
            if (mode==5 && i && i%3==0) {
                source.input[i]=source.input[i-1];
                view.keys[i].Key=view.keys[i-1].Key;
            }
        }
        const auto expected=source.Native();
        if (!page.Save_And_Sort(source.input.data(),n) || source.input!=expected) return 1;
    }
    const auto expected=view.Native();
    const auto original=view.input;
    const auto result=expected==original ? Page::Result::Identity : Page::Result::Changed;
    for (unsigned i : {0u,n/2,n-1}) {
        view.keys[i].Key^=0x80000000u;
        if (page.Reuse(view.input.data(),n)!=Page::Result::Miss || view.input!=original) return 2;
        view.keys[i].Key^=0x80000000u;
    }
    if (page.Reuse(view.input.data(),n-1)!=Page::Result::Miss || view.input!=original) return 3;
    if (mode==0) {
        std::swap(view.keys[0].Key,view.keys[n-1].Key);
        if (page.Reuse(view.input.data(),n)!=Page::Result::Miss || view.input!=original) return 4;
        std::swap(view.keys[0].Key,view.keys[n-1].Key);
    }
    if (page.Reuse(view.input.data(),n)!=result || view.input!=expected) return 5;
    return 0;
}

int Capacity(unsigned n,unsigned count) {
    Page page;
    Group group(n);
    for (unsigned i=0;i<count;++i) {
        group.keys[0].Key=i+1;
        auto in=group.input;
        if (!page.Save_And_Sort(in.data(),n) || in!=group.Native()) return 6;
    }
    group.keys[0].Key=count+1;
    auto in=group.input;
    if (page.Save_And_Sort(in.data(),n) || in!=group.input ||
        page.Reuse(in.data(),n)!=Page::Result::Miss || in!=group.input) return 7;
    if (count) {
        group.keys[0].Key=1;
        if (page.Reuse(in.data(),n)!=Page::Result::Changed || in!=group.Native()) return 8;
    }
    return 0;
}
}

int main() {
    std::mt19937 rng(1234567);
    for (unsigned n=2;n<=Page::limit;++n)
        for (unsigned mode=0;mode<6;++mode)
            if (int error=Compare(n,mode,rng)) {
                std::printf("error=%d n=%u mode=%u\n",error,n,mode);
                return error;
            }
    if (int error=Capacity(1,0)) return error;
    if (int error=Capacity(Page::limit+1,0)) return error;
    if (int error=Capacity(2,Page::groups)) return error;
    if (int error=Capacity(Page::limit,Page::capacity/Page::limit)) return error;
    std::puts("effect order differential, mismatch and capacity checks passed");
    return 0;
}
