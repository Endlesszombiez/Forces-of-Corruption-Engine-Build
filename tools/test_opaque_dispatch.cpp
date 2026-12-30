// Standalone MSVC x64 C++20. No game objects, graphics device or allocator.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "game/render/opaque_dispatch.hpp"
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>

namespace {
using engine::graphics::opaque::Dispatch;
using engine::graphics::opaque::Range;
using Native=game_stl::Vector<void*>;

void Check(bool ok,int line) {
    if (ok) return;
    std::fprintf(stderr,"Opaque dispatch check failed at line %d\n",line);
    std::abort();
}
#define CHECK(x) Check(bool(x),__LINE__)

struct Group {
    void* slots[8]{};
    Native native{slots,slots,slots+8};
};
unsigned tasks[12]{};

void Fill(Dispatch& d,Group& g,std::initializer_list<unsigned> order) {
    auto** local=d.Reserve(g.native,unsigned(order.size()));
    CHECK(local && local!=g.slots && g.native.Last==g.slots);
    for (auto i:order) *local++=&tasks[i];
}
void Expect(Range& range,std::initializer_list<unsigned> order) {
    auto** first=range.First();
    if (!order.size()) { CHECK(range.Last()==first); return; }
    CHECK(first && range.Last()==first+order.size());
    for (auto i:order) CHECK(*first++==&tasks[i]);
}

void Restore_During_Draw() {
    Group done,current,next,unrelated;
    Dispatch d;
    Fill(d,done,{8});
    Fill(d,current,{5,2,4,2});
    Fill(d,next,{7,1,6});
    CHECK(d.Visit(next.native) && d.Visit(unrelated.native));
    CHECK(d.Visit(current.native) && d.Visit(done.native) && d.Activate());
    Range a{done.native},b{current.native},c{next.native},other{unrelated.native};
    CHECK(other.First()==unrelated.slots && other.Last()==unrelated.slots);
    Expect(a,{8});
    a.Clear();
    Expect(a,{});
    Expect(b,{5,2,4,2});
    Expect(c,{7,1,6});
    std::sort(b.First(),b.Last(),[](void* x,void* y) {
        return static_cast<unsigned*>(x)<static_cast<unsigned*>(y);
    });
    Expect(b,{2,2,4,5});
    CHECK(!current.native.size() && !next.native.size() && !done.native.size());

    // A native append must first expose the current sorted group and the
    // untouched future group. A completed effect stays empty.
    Dispatch::Restore();
    CHECK(b.First()==current.slots && c.First()==next.slots);
    CHECK(!done.native.size() && current.native.size()==4 && next.native.size()==3);
    Expect(a,{});
    Expect(b,{2,2,4,5});
    Expect(c,{7,1,6});
    *current.native.Last++=&tasks[9];
    Expect(b,{2,2,4,5,9});
    // Emulate vector growth while a draw holds an existing Range.
    void* replacement[12]{};
    auto** end=std::copy(current.native.First,current.native.Last,replacement);
    current.native={replacement,end,replacement+12};
    *current.native.Last++=&tasks[3];
    std::fill_n(current.slots,8,nullptr);
    CHECK(b.First()==replacement);
    Expect(b,{2,2,4,5,9,3});
    c.Clear();
    Dispatch::Restore();
    CHECK(!done.native.size() && !next.native.size());
    Expect(b,{2,2,4,5,9,3});

    // A new dispatch is allowed after restoration, even though d and the
    // old range wrappers have not left their lexical scopes.
    {
        Group nested;
        Dispatch child;
        Fill(child,nested,{10,11});
        CHECK(child.Visit(nested.native) && child.Activate());
        Range active{nested.native};
        Expect(active,{10,11});
        Expect(b,{2,2,4,5,9,3});
        Dispatch::Restore();
        CHECK(nested.native.size()==2);
        Expect(active,{10,11});
    }
    b.Clear();
    Dispatch::Restore();
    CHECK(current.native.Last==replacement);
    Expect(b,{});
}

void Mixed() {
    Group a,b,c;
    Dispatch d;
    Fill(d,a,{2,1});
    Fill(d,c,{7,6,5});
    CHECK(d.Visit(a.native) && d.Visit(b.native) && d.Visit(c.native) && d.Activate());
    // Native siblings are installed after all local preflight, before
    // entering the registry loop. They can cause a reentrant append.
    *b.native.Last++=&tasks[4];
    Range current{a.native},native{b.native},pending{c.native};
    CHECK(current.Local() && pending.Local() && !native.Local());
    std::swap(current.First()[0],current.First()[1]);
    Expect(current,{1,2});
    current.Clear();
    Expect(native,{4});
    Dispatch::Restore();
    *b.native.Last++=&tasks[3];
    Expect(current,{});
    Expect(native,{4,3});
    Expect(pending,{7,6,5});
    CHECK(!pending.Local() && !current.Local());
    pending.Clear();
    native.Clear();
    CHECK(!a.native.size() && !b.native.size() && !c.native.size());
}

void Fallback() {
    Group a,b,untouched;
    Dispatch d;
    Fill(d,a,{4,1});
    Fill(d,b,{7,3,6});
    CHECK(d.Visit(a.native) && d.Visit(untouched.native));
    CHECK(!d.Activate()); // b is absent from the registry
    Range native{a.native};
    CHECK(native.First()==a.slots && native.Last()==a.slots);
    d.Materialize();
    Dispatch::Restore();
    Range other{b.native};
    Expect(native,{4,1});
    Expect(other,{7,3,6});
    CHECK(!untouched.native.size());
}

void Admission() {
    Group a,b;
    {
        Dispatch d;
        CHECK(!d.Activate());
        Native empty{};
        CHECK(!d.Reserve(empty,1));
        CHECK(!d.Reserve(a.native,9));
        CHECK(!d.Reserve(a.native,~0u));
        Fill(d,a,{1,2});
        CHECK(!d.Reserve(a.native,1));
        CHECK(d.Visit(a.native) && !d.Visit(a.native));
    }
    {
        Dispatch d;
        *b.native.Last++=&tasks[3];
        CHECK(!d.Reserve(b.native,1));
        Fill(d,a,{5});
        CHECK(!d.Visit(b.native));
        CHECK(b.native.size()==1 && b.slots[0]==&tasks[3]);
        b.native.Last=b.native.First;
        *a.native.Last++=&tasks[4];
        CHECK(!d.Visit(a.native));
        CHECK(a.native.size()==1 && a.slots[0]==&tasks[4]);
        a.native.Last=a.native.First;
    }
    {
        Dispatch d;
        Fill(d,a,{3,4});
        CHECK(d.Visit(a.native) && d.Activate());
        Range original{a.native};
        {
            Dispatch nested;
            Fill(nested,b,{8});
            CHECK(nested.Visit(b.native) && !nested.Activate());
        }
        Expect(original,{3,4});
        Dispatch::Restore();
        CHECK(a.native.size()==2 && !b.native.size());
    }
}

void Limits() {
    {
        Dispatch d;
        Group groups[129];
        for (unsigned i=0;i<128;++i) Fill(d,groups[i],{i%12});
        CHECK(!d.Reserve(groups[128].native,1));
        for (unsigned i=0;i<128;++i) CHECK(d.Visit(groups[i].native));
        CHECK(d.Activate());
        Dispatch::Restore();
        for (unsigned i=0;i<128;++i)
            CHECK(groups[i].native.size()==1 && groups[i].slots[0]==&tasks[i%12]);
        CHECK(!groups[128].native.size());
    }
    {
        Dispatch d;
        std::array<void*,2048> storage{};
        Native full{storage.data(),storage.data(),storage.data()+storage.size()};
        auto** local=d.Reserve(full,2048);
        CHECK(local);
        for (unsigned i=0;i<2048;++i) local[i]=&tasks[i%12];
        Group extra;
        CHECK(!d.Reserve(extra.native,1));
        CHECK(d.Visit(full) && d.Activate());
        Dispatch::Restore();
        CHECK(full.size()==2048);
        for (unsigned i=0;i<2048;++i) CHECK(storage[i]==&tasks[i%12]);
    }
}

void Unwind() {
    Group a,b;
    struct Draw_Error {};
    try {
        Dispatch d;
        Fill(d,a,{3,2});
        Fill(d,b,{5,4});
        CHECK(d.Visit(a.native) && d.Visit(b.native) && d.Activate());
        Range active{a.native};
        Expect(active,{3,2});
        throw Draw_Error{};
    } catch (const Draw_Error&) {}
    Dispatch::Restore();
    CHECK(!a.native.size() && !b.native.size());
    Dispatch retry;
    Fill(retry,a,{1});
    CHECK(retry.Visit(a.native) && retry.Activate());
    Range fresh{a.native};
    Expect(fresh,{1});
    fresh.Clear();
    Dispatch::Restore();
    CHECK(!a.native.size());
}
}

int main() {
    Restore_During_Draw();
    Mixed();
    Fallback();
    Admission();
    Limits();
    Unwind();
    std::puts("Opaque dispatch ownership, fallback, reentry and capacity checks passed");
    return 0;
}
