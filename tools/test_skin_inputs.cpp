// Exercise both production skin upload functions with an isolated ABI state.
#include "game/render/skin_inputs.hpp"
#include <cassert>
#include <cstdio>
#include <memory>

using namespace engine::graphics;
using namespace skin_inputs;

int main() {
    auto pool=std::make_unique<Pool>();
    float rows[4][12];
    for (int i=0;i<4;++i) for (int j=0;j<12;++j) rows[i][j]=float(16*i+j);
    int order[]={3,1,0,3};
    Source source{{},4,{},rows};
    Indices list{{},order,4,4};
    std::uint32_t upload[4][16]{};
    Transform_State state{};
    state.Upload=upload;
    state.Context=&source;
    state.Other_Context=&list;
    state.Use_Indices=state.Dirty_Transforms=1;
    std::uint8_t reference[256*48]{},result[256*48]{};
    int count=0;
    assert(Copy(state,&count,reference,false) && count==4);
    assert(Pointers(state,false)==state.Pointers);
    std::uint32_t expected[4][16];
    std::memcpy(expected,upload,sizeof expected);
    std::memset(upload,0,sizeof upload);
    Builder builder;
    Range range{},second{};
    assert(builder.Add(*pool,source,list,range));
    order[1]=2;
    assert(builder.Add(*pool,source,list,second));
    assert(builder.tasks==2 && builder.rows==4 && builder.indices==8 && builder.shared==1);
    assert(range.first==second.first && range.offset!=second.offset);
    auto alternate=std::make_unique<Pool>();
    rows[3][7]+=100;
    Builder other;
    assert(other.Add(*alternate,source,list,second));
    unsigned reads=0;
    state.Dirty_Transforms=1;
    {
        Binding outer(pool.get(),range,&source,&list,&reads);
        assert(!Binding::active);
        outer.Activate(state,&list);
        assert(Binding::active==&outer);
        // Destroy access to all source arrays before either upload.
        source.Rows=nullptr;
        list.Values=nullptr;
        std::memset(rows,0xa5,sizeof rows);
        std::memset(order,0x7f,sizeof order);
        assert(!Copy(state,&count,result,false));
        assert(Copy(state,&count,result,true)==result && count==4);
        assert(!std::memcmp(reference,result,sizeof result));
        assert(Pointers(state,true)==state.Pointers && !state.Dirty_Transforms);
        assert(!std::memcmp(upload,expected,sizeof upload));
        assert(state.Pointers[0]==upload+3 && state.Pointers[1]==upload+1 &&
               state.Pointers[2]==upload && state.Pointers[3]==upload+3);
        assert(reads==2);
        try {
            Binding nested(alternate.get(),second,&source,&list,&reads);
            assert(!Copy(state,&count,result,true));
            nested.Activate(state,&list);
            assert(Copy(state,&count,result,true) && std::memcmp(reference,result,192));
            state.Dirty_Transforms=1;
            assert(Pointers(state,true) && !state.Dirty_Transforms);
            assert(std::memcmp(upload,expected,sizeof upload));
            throw 7;
        } catch (int code) { assert(code==7); }
        assert(Copy(state,&count,result,true) && !std::memcmp(reference,result,192));
        assert(state.Dirty_Transforms && Pointers(state,true));
        assert(!std::memcmp(upload,expected,sizeof upload));
        Indices foreign=list;
        {
            Binding ordinary(nullptr,{},nullptr,nullptr,nullptr);
            state.Other_Context=&foreign;
            state.Context=nullptr;
            state.Use_Indices=state.Dirty_Transforms=0;
        }
        assert(state.Use_Indices && state.Dirty_Transforms);
        assert(state.Context==&source && state.Other_Context==&list);
        state.Other_Context=&foreign;
        assert(!Copy(state,&count,result,true));
        state.Other_Context=&list;
        state.Use_Indices=0;
        assert(!Copy(state,&count,result,true));
        state.Use_Indices=1;
        assert(reads==6);
    }
    assert(!Binding::active && !Copy(state,&count,result,true));
    assert(state.Pointers[0]==upload+3 && state.Context==&source && state.Other_Context==&list);
    list.Values=order;
    source.Rows=rows;
    for (auto& i:order) i=1;
    auto reject=[&] {
        const auto before=builder;
        assert(!builder.Add(*pool,source,list,second));
        assert(builder.rows==before.rows && builder.indices==before.indices && builder.tasks==before.tasks);
    };
    order[2]=-1; reject();
    order[2]=4; reject();
    order[2]=0;
    list.Capacity=3; reject(); list.Capacity=4;
    source.Count=257; reject(); source.Count=4;
    builder.indices=Pool::index_limit-3; reject();
    builder.indices=0;
    builder.last=nullptr;
    builder.rows=Pool::row_limit-3; reject();
    builder.rows=Pool::row_limit-4;
    assert(builder.Add(*pool,source,list,second));
    assert(builder.rows==Pool::row_limit);
    std::puts("Sealed skin uploads, dirty cache, nested callbacks, repeated bones and bounded fallback passed");
}
