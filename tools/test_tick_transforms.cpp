#include "game/render/tick_transforms.hpp"
#include <cassert>
#include <array>
#include <vector>

using namespace engine::graphics;
using namespace tick_transforms;

static_assert(Table::limit>=32768);

static void Collisions() {
    // Synthetic addresses are opaque identity keys and are never dereferenced.
    // Exercise more distinct matrices in one bucket than the former probe cap.
    auto table=std::make_unique<Table>();
    table->Clear();
    std::array<Key,48> keys{};
    unsigned found=0;
    for (std::uintptr_t address=16;address<(1u<<27) && found<keys.size();address+=16) {
        if (Table::Bucket(address)!=Table::Bucket(16)) continue;
        keys[found++]={address,123,4,5,6,7};
    }
    assert(found==keys.size());
    Id next=0;
    float rows[12]{};
    for (unsigned n=0;n<found;++n) {
        rows[3]=float(n);
        table->Write(keys[n],rows,nullptr,next);
    }
    for (unsigned n=0;n<found;++n) {
        const auto* v=table->Find(keys[n]);
        assert(v && v->current[3]==float(n) && v->id==(tag|(n+1)));
    }
    // Replace one non-head record with a new incarnation at the same address.
    auto changed=keys[1];
    ++changed.birth;
    rows[3]=100;
    table->Write(changed,rows,nullptr,next);
    assert(!table->Find(keys[1]) && table->Find(changed)->id==(tag|(found+1)));
    assert(table->Find(keys[0]) && table->Find(keys.back()));
    for (unsigned field=0;field<4;++field) {
        auto wrong=changed;
        if (field==0) ++wrong.parent;
        if (field==1) ++wrong.parent_birth;
        if (field==2) ++wrong.root;
        if (field==3) ++wrong.bone;
        assert(!table->Find(wrong));
    }
    assert(table->count==found && table->rewrites==1 && !table->dropped);
    table->Clear();
    assert(!table->Find(changed) && !table->count && !table->rewrites && !table->dropped);
    table->Write(keys.back(),rows,nullptr,next);
    for (unsigned n=0;n+1<found;++n) assert(!table->Find(keys[n]));
    assert(!table->Find(changed) && table->Find(keys.back())->current[3]==100);
}

static void Saturation() {
    int mode;
    const auto owner=reinterpret_cast<std::uintptr_t>(&mode);
    std::vector<std::array<float,12>> inputs(2*Table::limit);
    std::vector<Id> ids(Table::limit);
    for (unsigned frame=1;frame<=3;++frame) {
        Tick tick(&mode,9,frame,frame-1);
        // Alternate insertion order while cycling both publication buffers.
        // A valid key must keep its identity independent of its dense index.
        for (unsigned j=0;j<Table::limit;++j) {
            const auto i=frame==2 ? Table::limit-1-j : j;
            inputs[i][3]=float(frame*Table::limit+i);
            tick.Write(inputs[i].data(),nullptr);
        }
        for (unsigned i=Table::limit;i<inputs.size();++i) tick.Write(inputs[i].data(),nullptr);
        assert(!tick.Begin_Sky(&mode,3,1));
        // The highest one-based index must remain writable at capacity.
        const unsigned last=frame==2 ? 0 : Table::limit-1;
        tick.Write(inputs[last].data(),nullptr);
        const bool ok=tick.Publish(&mode,9,frame,frame);
        assert(ok);
        const auto* table=Published(owner,9,frame);
        assert(table && table->count==Table::limit && table->dropped==Table::limit && table->rewrites==1);
        for (unsigned i=Table::limit;i<inputs.size();++i)
            assert(!table->Find(Key::Read(inputs[i].data(),nullptr)));
        for (unsigned i=0;i<Table::limit;++i) {
            const auto* v=table->Find(Key::Read(inputs[i].data(),nullptr));
            assert(v && (v->id&tag) && v->current[3]==inputs[i][3]);
            if (frame==1) ids[i]=v->id;
            assert(v->id==ids[i]);
            assert(v->previous[3]==float((frame==1 ? 1 : frame-1)*Table::limit+i));
        }
    }
    Tick sparse(&mode,9,4,3);
    sparse.Write(inputs.back().data(),nullptr);
    assert(!sparse.Begin_Sky(&mode,3,Table::limit));
    assert(sparse.Begin_Sky(&mode,3,Table::limit-1));
    assert(!sparse.Begin_Sky(&mode,4,1));
    const bool ok=sparse.Publish(&mode,9,4,4);
    assert(ok);
    const auto* table=Published(owner,9,4);
    assert(table && table->count==1 && !table->dropped && !table->rewrites);
    assert(table->Find(Key::Read(inputs.back().data(),nullptr)));
    for (unsigned i=0;i<Table::limit;++i)
        assert(!table->Find(Key::Read(inputs[i].data(),nullptr)));
    assert(journal->sky==owner && journal->sky_birth==3);
    Tick next(&mode,9,5,4);
    assert(next.Publish(&mode,9,5,5) && !journal->sky);
    Reset();
    auto pages=std::make_unique<Pages>();
    for (auto& item:pages->page) item=~Id{};
    directory=pages.get();
    assert(!Sky_Key(&mode,&mode) && !pages->exhausted);
    assert(!Token(owner) && pages->exhausted);
    directory=nullptr;
}

static void Collection_Bindings() {
    struct Object { std::byte pad[0x38]; float transform[12]; } model{},child{},other{};
    int mode;
    Tick tick(&mode,4,1,0);
    assert(tick.Publish(&mode,4,1,1));
    Render render(&mode,4,1);
    auto* p=journal->Output_Children();
    assert(p);
    Binding b(&mode,&model,nullptr,&child,2,7);
    auto key=Key::Read(child.transform,&model);
    key.root=32;
    key.bone=2;
    const Playback clip{12,4,17};
    const auto write=[&](const Key& k) {
        const auto* value=p->rows.Write(k,child.transform,nullptr,next_id);
        assert(value);
        const auto i=p->rows.Index(k.matrix);
        p->ordinal[i]=7;
        p->bound[i]=true;
        p->playback[i]=clip;
        return value;
    };
    unsigned calls=0;
    auto valid=[&] { ++calls; return true; };
    assert(b.Matrix()==key.matrix);
    b.Check_Playback(b.Matrix(),clip,true,valid);
    assert(!calls && !b.Prepared_Row(key) && render.checked_misses==1);
    // A nested callback can append to a previously empty table.
    const auto* value=write(key);
    assert(b.Prepared_Row(key)==value);
    b.Check_Playback(b.Matrix(),clip,true,valid);
    assert(calls==1 && b.Prepared_Row(key)==value);
    auto changed=key;
    ++changed.birth;
    assert(!b.Prepared_Row(changed));
    p->ordinal[0]=6;
    assert(!b.Prepared_Row(key));
    p->ordinal[0]=7;
    const auto second=Key::Read(other.transform,&model);
    const auto* other_value=write(second);
    assert(b.Prepared_Row(second)==other_value);
    {
        Binding nested(&mode,&model,nullptr,&child,2,7);
        nested.Check_Playback(nested.Matrix(),clip,true,[] { return false; });
    }
    assert(binding==&b && !b.Prepared_Row(key));
    p->bound[0]=true;
    b.Check_Playback(b.Matrix(),Playback{12,4,18},true,valid);
    assert(calls==1 && !Matches_Playback(b.Matrix(),clip));
    // Same owner, same row count, different publication and insertion order.
    Tick next(&mode,4,2,1);
    assert(next.Publish(&mode,4,2,2));
    p=journal->Output_Children();
    assert(p);
    write(second);
    value=write(key);
    assert(b.Prepared_Row(key)==value);
    b.Revoke_Row(key.matrix);
    assert(!Prepared(key,7) && Prepared(second,7));
    Reset();
    assert(!b.Prepared_Row(key));
    b.Revoke_Row(key.matrix);
}

int main() {
    Collection_Bindings();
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
        struct Model { std::byte pad[0x38]; float world[12]; } model{};
        auto publish=[&]() {
            Tick t(&mode,9,11,90,true);
            t.Write(model.world,parent);
            assert(t.Publish(&mode,9,11,91));
        };
        publish();
        Render scope(&mode,9,11);
        Evaluation e(model.world,parent);
        assert(Evaluation::Select(model.world)!=model.world);
        Reset();
        publish();
        assert(Published(owner,9,11) && !scope.Current());
        e.Bind(rows,&model,2,rows);
        assert(!journal->evaluated->count);
    }
    Drain();
    Collisions();
    Saturation();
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
    // Scheduling must never decide whether an animation cut occurs.
    // With the same root, slot and bone alternate ready and late poses.
    auto playback_step=[&](unsigned sync,Id clip,Id generation,bool ready,bool paired) {
        Tick tick(&mode,9,sync,sync-1);
        model.transform[3]=float(sync);
        tick.Write(model.transform,parent);
        const auto root=tick.Root(model.transform,parent);
        assert(tick.Publish(&mode,9,sync,sync));
        Render scope(&mode,9,sync);
        Playback playback{clip,generation,sync};
        Evaluation eval(model.transform,parent,playback);
        assert(Evaluation::Select(model.transform)!=model.transform);
        child.transform[3]=float(30+sync);
        auto key=Key::Read(child.transform,&model);
        key.root=root;
        key.bone=1;
        if (ready) assert(Evaluation::Stage(key,2,child.transform,playback));
        eval.Bind(child.transform,&model,1,child.transform,2);
        const auto* result=ready ? Prepared(key,2) : Evaluated(key);
        assert(result && result->previous[3]==float(30+sync-unsigned(paired)));
        assert((result->id>>60)==(ready ? 11u : 8u));
        if (sync==15) {
            // A second late evaluation of the same slot in this tick
            // replaces the paired row, now with a different clip.
            Evaluation changed(model.transform,parent,Playback{clip+1,generation,sync});
            assert(Evaluation::Select(model.transform)!=model.transform);
            child.transform[3]=80;
            changed.Bind(child.transform,&model,1,child.transform,2);
            const auto* replaced=Evaluated(key);
            assert(replaced && replaced->previous[3]==80 && replaced->current[3]==80);
        }
    };
    playback_step(5,1,1,true,false);
    playback_step(6,1,1,false,true);
    playback_step(7,1,1,true,true);
    playback_step(8,2,1,false,false);
    playback_step(9,3,1,true,false);
    playback_step(10,3,2,false,false);
    playback_step(11,3,3,true,false);
    playback_step(12,3,4,true,false);
    playback_step(13,3,4,false,true);
    playback_step(14,3,5,false,false);
    playback_step(15,3,5,false,true);
    Reset();
    std::puts("Verified tick publication, collisions, identity, reuse, wrap, invalidation, cancellation and saturation");
}
