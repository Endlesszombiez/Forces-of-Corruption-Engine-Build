#include "game/render/tick_transforms.hpp"
#include <cassert>
#include <array>
#include <vector>

using namespace engine::graphics;
using namespace tick_transforms;

int main() {
    int mode;
    alignas(16) std::byte parent[128]{};
    float rows[12]={1,0,0,4,0,1,0,0,0,0,1,0};
    const auto owner=reinterpret_cast<std::uintptr_t>(&mode);
    auto lookup=[&](unsigned frame) {
        const auto* table=Published(owner,9,frame);
        return table ? table->Find(Key::Read(rows,parent)) : nullptr;
    };
    Value saved;
    {
        Tick first(&mode,9,0xffffffffu,80);
        writer->Write(rows,parent);
        rows[3]=8;
        writer->Write(rows,parent);
        assert(!lookup(0xffffffffu));
        assert(first.Publish(&mode,9,0xffffffffu,81));
        saved=*lookup(0xffffffffu);
        assert(saved.previous[3]==8 && saved.current[3]==8 && saved.id>>63);
    }
    {
        Tick second(&mode,9,0,81);
        rows[3]=12;
        writer->Write(rows,parent);
        rows[3]=20;
        writer->Write(rows,parent);
        assert(second.Publish(&mode,9,0,82));
        rows[3]=-1;
        const auto* result=lookup(0);
        assert(result->id==saved.id && result->previous[3]==8 && result->current[3]==20);
        assert(!Published(owner,10,0) && !Published(owner+1,9,0));
        motion::Created(parent+0x38);
        assert(!lookup(0));
    }
    for (unsigned i=1;i<=4;++i) {
        Tick tick(&mode,9,i,81+i);
        rows[3]=float(i);
        writer->Write(rows,parent);
        if (i==2) {
            motion::Created(rows);
            rows[3]=22;
            writer->Write(rows,parent);
        }
        assert(tick.Publish(&mode,9,i,82+i));
        const auto* pose=lookup(i);
        assert(pose && pose->current[3]==rows[3] && pose->id!=saved.id);
        if (i<=2) assert(pose->previous[3]==rows[3]);
        if (i==3) assert(pose->previous[3]==22);
        if (i==4) assert(pose->previous[3]==3);
    }
    // No draw between publications, then a missed sync or mode change.
    {
        Tick gap(&mode,9,6,86);
        rows[3]=55;
        writer->Write(rows,parent);
        assert(gap.Publish(&mode,9,6,87) && lookup(6)->previous[3]==55);
    }
    for (int i=0;i<4;++i) {
        Tick invalid(&mode,9,7,87);
        writer->Write(rows,parent);
        assert(!invalid.Publish(i==0 ? nullptr : &mode,i==1 ? 10 : 9,i==2 ? 8 : 7,i==3 ? 87 : 88));
        assert(!lookup(7) && !writer);
    }
    {
        Tick outer(&mode,9,8,88);
        Tick inner(&mode,9,8,88);
        assert(!writer && !inner.Publish(&mode,9,8,89) && !outer.Publish(&mode,9,8,89));
    }
    {
        Tick cancelled(&mode,9,9,89);
        writer->Write(rows,parent);
        Reset();
        assert(!writer && !cancelled.Publish(&mode,9,9,90));
    }
    {
        std::vector<std::array<float,12>> inputs(2*Table::limit);
        Tick full(&mode,9,10,90);
        for (auto& m:inputs) writer->Write(m.data(),nullptr);
        assert(full.Publish(&mode,9,10,91));
        const auto& table=*Published(owner,9,10);
        assert(table.count==Table::limit && table.dropped==Table::limit);
        assert(table.Find(Key::Read(inputs[0].data(),nullptr)));
        assert(!table.Find(Key::Read(inputs.back().data(),nullptr)));
    }
    Reset();
    assert(saved.current[3]==8);

    Id root_id=0;
    for (unsigned frame=1;frame<=5;++frame) {
        Tick tick(&mode,9,frame,frame);
        assert(tick.Accepts(&mode,9,frame,frame+1));
        assert(!tick.Accepts(&mode,9,frame,frame+2) && !tick.Accepts(&mode,8,frame,frame+1));
        if (frame==2) tick.Write(rows,parent); // diverges before final observation
        if (frame==4) motion::Created(rows);
        rows[3]=float(frame);
        if (frame==5) tick.Write(rows,parent); // exact paid transition
        const auto id=tick.Root(rows,parent);
        assert(id && (id&tag));
        assert((id!=root_id)==(frame==1 || frame==4));
        root_id=id;
        assert(tick.Root(rows,parent)==id && !tick.Root(nullptr,parent) && !tick.Root(rows,nullptr));
        assert(tick.Publish(&mode,9,frame,frame+1) && !tick.Root(rows,parent));
        const auto* v=lookup(frame);
        assert(v && v->id==id && v->current[3]==frame);
        assert(v->previous[3]==(frame==5 ? frame-1 : frame));
    }
    Reset();
    struct Object { std::byte pad[0x38]; float transform[12]; } model{},child{},fixed{};
    for (unsigned frame=1;frame<=4;++frame) {
        model.transform[3]=float(frame);
        child.transform[3]=20.f+frame;
        float offset[12]{};
        offset[3]=40.f+frame;
        Tick input(&mode,9,frame,frame);
        input.Write(model.transform,parent);
        input.Attachment(fixed.transform,&model,offset);
        assert(input.Publish(&mode,9,frame,frame+1));
        Render scope(&mode,9,frame);
        assert(rendering==&scope);
        auto* authored=scope.Current()->Find(Key::Read(fixed.transform,&model));
        assert(authored && authored->current[3]==offset[3]);
        assert(authored->previous[3]==(frame==1 ? 41.f : 39.f+frame));
        Evaluation origin(model.transform,parent);
        const auto* root=Evaluation::Select(model.transform);
        assert(root!=model.transform && root[3]==frame);
        origin.Bind(child.transform,&model,frame<3 ? 1 : 2,child.transform);
        auto* value=Evaluated(Key::Read(child.transform,&model));
        assert(value && value->current[3]==20.f+frame);
        assert(value->previous[3]==(frame%2 ? 20.f+frame : 19.f+frame));
        {
            Evaluation nested(child.transform,&model);
            assert(Evaluation::Select(model.transform)==model.transform);
        }
        model.transform[3]=-1;
        assert(Evaluation::Select(model.transform)==model.transform);
        if (frame==4) {
            Reset();
            assert(Evaluation::Select(model.transform)==model.transform);
            origin.Bind(child.transform,&model,2,child.transform);
            assert(!scope.Current());
        }
    }
    assert(!evaluation && !rendering);
    Reset();
    for (unsigned n=1;n<=4;++n) {
        Tick tick(&mode,9,n,n-1);
        model.transform[3]=n<3 ? 0.f : 5.f;
        const auto id=tick.Root(model.transform,parent);
        assert(id && (n==1 || id==root_id));
        root_id=id;
        assert(tick.Publish(&mode,9,n,n));
        Render scope(&mode,9,n);
        Evaluation e(model.transform,parent);
        assert(Evaluation::Select(model.transform)!=model.transform);
        child.transform[3]=model.transform[3]+float(n);
        e.Bind(child.transform,&model,1,child.transform);
        const auto* value=Evaluated(Key::Read(child.transform,&model));
        assert(value && value->previous[3]==(n%2 ? value->current[3] : value->current[3]-1));
    }
    Reset();
    std::puts("Verified tick publication, repeat writes, reuse, wrap, invalidation, cancellation and saturation");
}
