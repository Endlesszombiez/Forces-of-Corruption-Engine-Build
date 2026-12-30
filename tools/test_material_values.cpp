#include "game/render/material_values.hpp"
#include "game/render/material_frame.hpp"
#include <cassert>
#include <cstdio>
#include <memory>
#include <utility>
#include <stdexcept>

namespace engine::graphics {
const Instance_Parameter_Methods* Instance_Parameter_Table(Instance_Parameter_Kind kind) noexcept {
    static const Instance_Parameter_Methods tables[6]{};
    return tables+unsigned(kind);
}
}

using namespace engine::graphics;
struct Resource {
    unsigned refs=1,pins=0;
    unsigned AddRef() { ++pins; return ++refs; }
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
    void* handles[9]{};
    void* other[9]{};
    assert(values.Copy({},resolve,handles)==Fail::None);
    auto invalid=list;
    invalid.End--;
    assert(values.Copy(invalid,resolve,handles)==Fail::Range);
    auto* saved=items[8];
    items[8]=nullptr;
    assert(values.Copy(list,resolve,handles)==Fail::Unknown && !values.Size());
    assert(texture.refs==1 && cube.refs==1);
    items[8]=saved;
    sky.Texture=&b;
    assert(values.Copy(list,resolve,handles)==Fail::Texture && texture.refs==1);
    sky.Texture=&cube;
    {
        materials::Values<9,Resource> nested;
        assert(nested.Copy(list,resolve,other)==Fail::None);
        assert(values.Copy(list,resolve,handles)==Fail::None);
        assert(texture.refs==3 && cube.refs==3);
    }
    assert(texture.refs==2 && cube.refs==2 && values.Size()==9);
    assert(values.Copy(list,resolve,handles)==Fail::Capacity);
    const materials::Binding<Resource> binding{values.At(0),handles,9};
    {
        using Page=materials::Page<9,8,Resource>;
        auto source=std::make_shared<Page>();
        materials::Binding<Resource> original{nullptr,other,0};
        unsigned slot,duplicate;
        assert(source->Add(7,5,list,resolve,original,&slot)==Fail::None && slot==8);
        assert(source->Find(7,5,list,resolve,original,&duplicate)==Fail::None && slot==duplicate);
        assert(source->Add(0,5,list,resolve,original)==Fail::Capacity);
        assert(source->Size()==9 && materials::Same(binding,original));
        const unsigned pins=texture.pins+cube.pins;
        std::shared_ptr<const Page> view=source;
        source.reset(); // ACT may keep using descriptors after tape cleanup.
        void* current[9]{};
        materials::Binding<Resource> next{nullptr,current,0};
        assert(view->At(0,7,5,list,resolve,next)==Fail::Range);
        assert(view->At(9,7,5,list,resolve,next)==Fail::Range);
        assert(view->At(slot,7,4,list,resolve,next)==Fail::Mismatch);
        assert(view->At(slot,15,5,list,resolve,next)==Fail::Mismatch);
        assert(view->At(slot,7,5,list,resolve,next)==Fail::None && materials::Same(next,original));
        assert(view->Find(7,5,invalid,resolve,next)==Fail::Range);
        assert(view->Find(15,5,list,resolve,next)==Fail::Miss);
        assert(view->Find(7,4,list,resolve,next)==Fail::Mismatch);
        auto shorter=list;
        shorter.Last--;
        assert(view->Find(7,5,shorter,resolve,next)==Fail::Mismatch);
        numeric[0].words[0]^=1; // NaN payload
        assert(view->At(slot,7,5,list,resolve,next)==Fail::Mismatch);
        assert(view->Find(7,5,list,resolve,next)==Fail::Mismatch);
        numeric[0].words[0]^=1;
        numeric[5].base.Methods=numeric[0].base.Methods; // same width, wrong kind
        assert(view->Find(7,5,list,resolve,next)==Fail::Mismatch);
        numeric[5].base.Methods=Instance_Parameter_Table(Instance_Parameter_Kind::Int);
        numeric[3].base.Hash++;
        assert(view->Find(7,5,list,resolve,next)==Fail::Mismatch);
        numeric[3].base.Hash--;
        std::swap(items[6],items[7]);
        assert(view->Find(7,5,list,resolve,next)==Fail::Mismatch);
        std::swap(items[6],items[7]);
        empty.Texture=&cube;
        assert(view->Find(7,5,list,resolve,next)==Fail::Mismatch);
        empty.Texture=nullptr;
        sky.Texture=&texture;
        assert(view->At(slot,7,5,list,resolve,next)==Fail::Mismatch);
        assert(view->Find(7,5,list,resolve,next)==Fail::Mismatch);
        sky.Texture=&b;
        assert(view->Find(7,5,list,resolve,next)==Fail::Texture);
        sky.Texture=&cube;
        items[8]=nullptr;
        assert(view->Find(7,5,list,resolve,next)==Fail::Unknown);
        items[8]=saved;
        numeric[5].base.Methods=nullptr;
        assert(view->Find(7,5,list,resolve,next)==Fail::Unknown);
        numeric[5].base.Methods=Instance_Parameter_Table(Instance_Parameter_Kind::Int);
        numeric[1].base.Handle=nullptr;
        assert(view->Find(7,5,list,resolve,next)==Fail::None);
        assert(!current[1] && !materials::Same(binding,next));
        numeric[1].base.Handle=&a;
        assert(view->Find(7,5,list,resolve,next)==Fail::None);
        assert(next.first==original.first && materials::Same(binding,next));
        assert(texture.pins+cube.pins==pins);
        assert(texture.refs==3 && cube.refs==3);
        materials::Apply(next,true,[&](unsigned){return &b;},
            [&](void* h,const void*,unsigned){assert(h==&b);},
            [&](void* h,Resource*){assert(h==&b);});
        assert(current[1]==&b && other[1]==&a && !materials::Same(original,next));
        assert(materials::Same(binding,original));
        materials::Values<9,Resource> changed;
        numeric[0].words[0]^=1;
        assert(changed.Copy(list,resolve,current)==Fail::None);
        numeric[0].words[0]^=1;
        const materials::Binding<Resource> changed_binding{changed.At(0),current,9};
        assert(!materials::Same(binding,changed_binding));
        changed.Clear();
        empty.Texture=&cube;
        assert(changed.Copy(list,resolve,current)==Fail::None);
        empty.Texture=nullptr;
        assert(!materials::Same(binding,changed_binding));
    }
    assert(texture.refs==2 && cube.refs==2);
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
    materials::Apply(binding,false,lookup,number,resource);
    assert(index==9 && !lookups);
    index=0;
    expected=&b;
    materials::Apply(binding,true,lookup,number,resource);
    assert(index==9 && lookups==9);
    index=0;
    try {
        materials::Apply(binding,false,lookup,number,[](void*,Resource*){throw 1;});
        assert(false);
    } catch (int) { assert(index==4); }
    auto recording=values.At(4)->resource;
    values.Clear();
    assert(!values.Size() && texture.refs==1 && !cube.refs);
    recording.Reset();
    assert(!texture.refs);
    std::puts("Owned material values, cross-view descriptor reuse, null and duplicate bindings, reload, unwind and pin transfer passed");
}
