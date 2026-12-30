#include "game/render/material_values.hpp"
#include "game/render/material_frame.hpp"
#include <cassert>
#include <cstdio>
#include <stdexcept>

namespace engine::graphics {
const Instance_Parameter_Methods* Instance_Parameter_Table(Instance_Parameter_Kind kind) noexcept {
    static const Instance_Parameter_Methods tables[6]{};
    return tables+unsigned(kind);
}
}

using namespace engine::graphics;
struct Resource {
    unsigned refs=1;
    unsigned AddRef() { return ++refs; }
    unsigned Release() { assert(refs); return --refs; }
};
struct Numeric { Instance_Parameter base; unsigned words[4]; };

int main() {
    materials::Table type;
    int a,b;
    void* first=&a;
    void* second=&b;
    assert(!type.Matches(&first));
    type.Register(&first);
    assert(type.Matches(&first) && !type.Matches(&second) && !type.Matches(nullptr));

    using Fail=materials::Failure;
    Resource texture,cube;
    auto resolve=[&](void* p,Resource*& r) {
        if (p!=&texture && p!=&cube) return false;
        r=static_cast<Resource*>(p);
        return true;
    };
    Numeric numeric[6]{};
    Instance_Texture_Parameter diffuse{},sky{},empty{};
    Instance_Parameter* items[9]{};
    for (unsigned i=0;i<6;++i) {
        numeric[i].base.Methods=Instance_Parameter_Table(Instance_Parameter_Kind(i));
        numeric[i].base.Hash=i;
        numeric[i].base.Handle=&a;
        for (unsigned j=0;j<4;++j) numeric[i].words[j]=0x7fc00100+i*16+j;
        items[i]=&numeric[i].base;
    }
    diffuse.Base=sky.Base=empty.Base=numeric[4].base;
    diffuse.Texture=&texture;
    sky.Texture=&cube;
    items[4]=&diffuse.Base;
    items[6]=&sky.Base;
    items[7]=&empty.Base;
    items[8]=items[0];
    game_stl::Vector<Instance_Parameter*> list{items,items+9,items+9};
    materials::Values<9,Resource> values;
    assert(values.Copy({},resolve)==Fail::None);
    auto invalid=list;
    invalid.End--;
    assert(values.Copy(invalid,resolve)==Fail::Range);
    auto* saved=items[8];
    items[8]=nullptr;
    assert(values.Copy(list,resolve)==Fail::Unknown && !values.Size());
    assert(texture.refs==1 && cube.refs==1);
    items[8]=saved;
    sky.Texture=&b;
    assert(values.Copy(list,resolve)==Fail::Texture && texture.refs==1);
    sky.Texture=&cube;
    {
        materials::Values<9,Resource> nested;
        assert(nested.Copy(list,resolve)==Fail::None);
        assert(values.Copy(list,resolve)==Fail::None);
        assert(texture.refs==3 && cube.refs==3);
    }
    assert(texture.refs==2 && cube.refs==2 && values.Size()==9);
    assert(values.Copy(list,resolve)==Fail::Capacity);
    {
        materials::Values<9,Resource> copy;
        assert(copy.Copy(list,resolve)==Fail::None);
        auto* a=values.At(0);
        auto* b=copy.At(0);
        assert(materials::Same(a,b,9));
        b[8].data[2]^=std::byte{1};
        assert(!materials::Same(a,b,9));
        b[8].data[2]^=std::byte{1};
        b[7].resource=&cube;
        assert(!materials::Same(a,b,9));
        b[7].resource.Reset();
        b[1].handle=nullptr;
        assert(!materials::Same(a,b,9));
        b[1].handle=a[1].handle;
        assert(materials::Same(a,b,9));
    }
    std::memset(numeric,0,sizeof numeric);
    std::memset(items,0,sizeof items);
    diffuse.Texture=sky.Texture=nullptr;
    texture.Release();
    cube.Release();
    unsigned index=0,lookups=0;
    void* expected=&a;
    auto lookup=[&](unsigned hash) -> void* {
        assert(index==0 && hash==(lookups==8 ? 0 : lookups>=6 ? 4 : lookups));
        ++lookups;
        return &b;
    };
    auto number=[&](void* handle,const void* data,unsigned size) {
        constexpr unsigned sizes[]={4,8,12,16,0,4,0,0,4};
        assert(handle==expected && size==sizes[index]);
        unsigned words[4];
        std::memcpy(words,data,size);
        for (unsigned j=0;j<size/4;++j) assert(words[j]==0x7fc00100+(index==8 ? 0 : index)*16+j);
        ++index;
    };
    auto resource=[&](void* handle,Resource* r) {
        assert(handle==expected && (index==4 ? r==&texture : index==6 ? r==&cube : index==7 && !r));
        ++index;
    };
    materials::Apply(values.At(0),9,false,lookup,number,resource);
    assert(index==9 && !lookups);
    index=0;
    expected=&b;
    materials::Apply(values.At(0),9,true,lookup,number,resource);
    assert(index==9 && lookups==9);
    index=0;
    try {
        materials::Apply(values.At(0),9,false,lookup,number,[](void*,Resource*){throw 1;});
        assert(false);
    } catch (int) { assert(index==4); }
    auto recording=values.At(4)->resource;
    values.Clear();
    assert(!values.Size() && texture.refs==1 && !cube.refs);
    recording.Reset();
    assert(!texture.refs);
    std::puts("Owned material values, null and duplicate bindings, reload, unwind and pin transfer passed");
}
