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

namespace {
struct Texture_View final : IUnknown {
    IUnknown* identity=this;
    HRESULT result=S_OK;
    ULONG refs=1;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid,void** out) noexcept override {
        *out=nullptr;
        if (iid!=__uuidof(IUnknown)) return E_NOINTERFACE;
        if (result==S_OK && identity) {
            identity->AddRef();
            *out=identity;
        }
        return result;
    }
    ULONG STDMETHODCALLTYPE AddRef() noexcept override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() noexcept override { assert(refs); return --refs; }
};

void Texture_Exclusion() {
    Texture_View movie,other,alias;
    alias.identity=&movie;
    {
        materials::Page<5,4,IUnknown> page;
        assert(!page.Excludes_Texture(nullptr));
        assert(page.Excludes_Texture(&movie));
        Numeric number{};
        number.base.Methods=Instance_Parameter_Table(Instance_Parameter_Kind::Float);
        Instance_Texture_Parameter empty{},first{},last{};
        empty.Base.Methods=first.Base.Methods=last.Base.Methods=
            Instance_Parameter_Table(Instance_Parameter_Kind::Texture);
        first.Texture=static_cast<IUnknown*>(&other);
        last.Texture=static_cast<IUnknown*>(&alias);
        Instance_Parameter* items[]={&number.base,&empty.Base,&first.Base,&first.Base,&last.Base};
        auto resolve=[](void* p,IUnknown*& resource) { resource=static_cast<IUnknown*>(p); return true; };
        void* handles[5]{};
        materials::Binding<IUnknown> out{nullptr,handles,0};
        const game_stl::Vector<Instance_Parameter*> prefix{items,items+4,items+5};
        const game_stl::Vector<Instance_Parameter*> tail{items+4,items+5,items+5};
        assert(page.Add(1,1,prefix,resolve,out)==materials::Failure::None);
        assert(page.Excludes_Texture(&movie) && !page.Excludes_Texture(&other));
        movie.result=E_NOINTERFACE;
        assert(!page.Excludes_Texture(&movie));
        movie.result=S_OK;
        other.result=E_FAIL;
        assert(!page.Excludes_Texture(&movie));
        other.result=S_OK;
        other.identity=nullptr;
        assert(!page.Excludes_Texture(&movie));
        other.identity=&other;
        assert(page.Add(2,1,tail,resolve,out)==materials::Failure::None);
        last.Texture=nullptr; // Use only the immutable pin, even after a wrapper changes.
        assert(!page.Excludes_Texture(&movie));
        assert(movie.refs==1 && other.refs==3 && alias.refs==2);
    }
    assert(movie.refs==1 && other.refs==1 && alias.refs==1);
}
}

int main() {
    Texture_Exclusion();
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
    {
        // The source allocation identifies its own shape. A fresh view
        // receives only the erased tape field, never a paid-page flag.
        using Supplement=materials::Supplement<Resource>;
        Supplement source,view;
        unsigned allocation=0;
        std::shared_ptr<void> tape;
        materials::Binding<Resource> original{nullptr,other,0};
        assert(!source && !source.Bytes() && !source.Size());
        assert(view.Find(1,5,list,resolve,original)==Fail::Miss);
        source.Create(tape,true);
        const auto compact=source.Bytes();
        assert(compact && compact<4096 && tape.get()==source.Identity());
        assert(source.Add(1,5,list,resolve,original,allocation)==Fail::None && materials::Same(original,binding));
        void* extra[9]{};
        materials::Binding<Resource> pending{nullptr,extra,0};
        for (unsigned i=2;i<=7;++i) assert(source.Add(i,5,list,resolve,pending,allocation)==Fail::None);
        auto one=list;
        one.Last=one.First+1;
        assert(source.Add(8,5,one,resolve,pending,allocation)==Fail::None && source.Size()==64);
        const auto pins=texture.pins+cube.pins;
        assert(source.Bytes()==compact);
        assert(source.Add(9,5,list,resolve,pending,allocation)==Fail::None && !allocation);
        const auto overflow=source.Bytes();
        assert(overflow==compact+sizeof(materials::Page<8192,2048,Resource>));
        assert(source.Size()==73 && source.Identity()==tape.get());
        assert(texture.pins+cube.pins==pins+2 && materials::Same(original,binding));
        const auto* spilled=pending.first;
        // Both blocks survive the source and tape via the ACT view.
        source.Reset();
        view.Read(tape);
        tape.reset();
        assert(view.Bytes()==overflow && view.Size()==73 && !source && !source.Bytes());
        assert(view.Find(10,5,list,resolve,pending)==Fail::Miss);
        assert(view.Find(9,5,list,resolve,pending)==Fail::None && pending.first==spilled);
        assert(view.Find(9,6,list,resolve,pending)==Fail::Mismatch);
        assert(view.Find(1,6,list,resolve,pending)==Fail::Mismatch);
        numeric[1].words[1]^=1;
        assert(view.Find(1,5,list,resolve,pending)==Fail::Mismatch);
        numeric[1].words[1]^=1;
        sky.Texture=&texture;
        assert(view.Find(1,5,list,resolve,pending)==Fail::Mismatch);
        sky.Texture=&cube;
        numeric[0].base.Handle=&b;
        assert(view.Find(1,5,list,resolve,pending)==Fail::None);
        assert(pending.first==original.first && extra[0]==&b && extra[8]==&b && other[0]==&a);
        numeric[0].base.Handle=&a;
        assert(texture.refs==10 && cube.refs==10 && texture.pins+cube.pins==pins+2);
        view.Reset();
        assert(texture.refs==2 && cube.refs==2 && !view.Size());

        // Collision exhaustion is independent of value capacity.
        source.Create(tape,true);
        for (unsigned i=0;i<8;++i) assert(source.Add(32*i,5,one,resolve,pending,allocation)==Fail::None);
        assert(source.Bytes()==compact);
        for (unsigned i=0;i<8;++i)
            assert(source.Add(256+2048*i,5,one,resolve,pending,allocation)==Fail::None);
        assert(source.Add(256+2048*8,5,one,resolve,pending,allocation)==Fail::Capacity);
        assert(source.Bytes()==overflow && source.Size()==16 && !allocation);
        view.Read(tape);
        assert(view.Add(1,5,one,resolve,pending,allocation)==Fail::Capacity && view.Size()==16);
        assert(view.Find(224,5,one,resolve,pending)==Fail::None);
        assert(view.Find(256,5,one,resolve,pending)==Fail::None);
        assert(view.Find(256+2048*8,5,one,resolve,pending)==Fail::Miss);
        source.Reset();
        view.Reset();
        tape.reset();

        // Non-paid sources retain full capacity with the same read API.
        source.Create(tape,false);
        assert(source.Bytes()>compact && source.Bytes()>=sizeof(materials::Page<8192,2048,Resource>));
        for (unsigned i=0;i<9;++i) assert(source.Add(i,5,list,resolve,pending,allocation)==Fail::None);
        view.Read(tape);
        assert(source.Bytes()==view.Bytes() && view.Size()==81);
        assert(view.Find(8,5,list,resolve,pending)==Fail::None && materials::Same(binding,pending));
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
