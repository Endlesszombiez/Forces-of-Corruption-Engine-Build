// Standalone MSVC x64 C++20. Use the actual Scene, queue, histories, birth
// counters, attachment invalidation and Renderable destructor. Stub unrelated
// renderer services so no game startup or graphics device is required.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "game/render/rigid_scene.hpp"
#include "game/render/mesh_inputs.hpp"
#include <cstdlib>
#include <optional>

std::uint32_t RefCountClass::AddRef() { std::abort(); }
std::uint32_t RefCountClass::Release() { std::abort(); }
RefCountClass::~RefCountClass()=default;
void RefCountClass::Destroy() { std::abort(); }
MultiLinkedListMember::~MultiLinkedListMember()=default;
namespace engine::graphics {
Renderable::Renderable() : Transform{1,0,0,0,0,1,0,0,0,0,1,0},Parent(nullptr) {
    motion::Created(Transform);
}
const Renderable_Type* Renderable::Runtime_Type() const noexcept { std::abort(); }
std::uintptr_t Renderable::Set_Transform(const float*) { std::abort(); }
void* Renderable::Get_Transform() { std::abort(); }
void Renderable::Update_Parent() { std::abort(); }
void Renderable::Set_Render_Flag(std::uint8_t) { std::abort(); }
Renderable_Bounds* Renderable::Cull_Bounds() { std::abort(); }
}

namespace {
using namespace engine::graphics;
using rigid::Id;
using rigid::Matrix;
using rigid::Pose;

void Check(bool ok,int line) {
    if (ok) return;
    std::fprintf(stderr,"Rigid scene check failed at line %d\n",line);
    std::abort();
}
#define CHECK(test) Check((test),__LINE__)

struct Object final : Renderable {
    void* Clone() override { std::abort(); }
    const char* Name() const noexcept override { std::abort(); }
    float Local_Bounds(float*) override { std::abort(); }
};

Matrix At(float x) { return {{1,0,0,x,0,1,0,0,0,0,1,0}}; }
struct Fixture {
    int mode=0;
    Object layer;
    std::optional<Object> parent{std::in_place},child{std::in_place};
    std::unique_ptr<Render_Task_Context> context=std::make_unique<Render_Task_Context>();
    Camera_Geometry camera{};
    Fixture() {
        rigid::Reset();
        child->Set_Attachment_Parent(&*parent);
        camera.Near=1;
        camera.Far=1000;
        camera.Aspect=1;
        camera.Fov=1;
        camera.Projection[0]=camera.Projection[5]=1;
        camera.Projection[10]=camera.Projection[14]=-1;
        Set(0,0);
    }
    ~Fixture() { rigid::Reset(); }
    void Set(float eye,float position) {
        const auto transform=At(eye),inverse=At(-eye);
        std::memcpy(camera.Transform,transform.row,48);
        std::memcpy(camera.Inverse,inverse.row,48);
        child->Transform[3]=position;
    }
    void Publish(unsigned tick) {
        tick_transforms::Tick update(&mode,rigid::epoch,tick,tick-1);
        CHECK(tick_transforms::writer==&update);
        update.Write(child->Transform,&*parent);
        CHECK(update.Publish(&mode,rigid::epoch,tick,tick));
    }
    struct Display {
        Fixture& f;
        rigid::World world;
        rigid::Frame frame;
        rigid::Scene scene;
        Matrix visual{};
        bool translated;
        Display(Fixture& fixture,unsigned tick,float alpha,bool bind,bool observe=true,bool replace=false)
            : f(fixture),frame(true,&f.mode,tick,alpha,0,true),scene(f.context.get(),&f.layer) {
            CHECK(rigid::active==&scene);
            const auto original=f.camera;
            translated=observe && scene.Visual_Camera(f.camera,visual);
            if (bind) scene.Bind_Endpoint();
            if (replace) motion::Created(f.layer.Transform);
            scene.Capture(f.context.get(),&*f.child,f.child->Transform);
            scene.Capture(f.context.get(),&*f.child,f.child->Transform);
            auto view=f.camera;
            if (translated) std::memcpy(view.Transform,visual.row,48);
            scene.Submit(f.context.get(),view);
            CHECK(!std::memcmp(&original,&f.camera,sizeof original));
        }
        Pose Expect(float x) {
            Pose pair{};
            Id identity=0;
            Matrix sampled{};
            CHECK(scene.Sample(f.child->Transform,&sampled,&identity,&pair));
            CHECK(identity && pair.id==identity && sampled==At(x));
            CHECK(!std::memcmp(f.child->Transform,pair.current.row,48));
            return pair;
        }
        void Reject() {
            Pose pair{};
            Matrix sampled=At(-99);
            Id identity=42;
            CHECK(!scene.Sample(f.child->Transform,&sampled,&identity,&pair));
            CHECK(!pair.id && identity==42 && sampled==At(-99));
        }
    };
    // Seed a camera cut, then capture the moving source display. The
    // following endpoint uses the same simulation tick and the same lens.
    Pose Seed() {
        Display(*this,10,.25f,false).Reject();
        Set(4,8);
        Display source(*this,11,.25f,false);
        CHECK(source.translated && source.visual==At(1));
        const auto pair=source.Expect(2);
        CHECK(!(pair.id&(tick_transforms::tag|tick_transforms::animated)));
        CHECK(pair.previous==At(0) && pair.current==At(8));
        return pair;
    }
};

void Endpoints() {
    Fixture f;
    const auto source=f.Seed();
    Fixture::Display(f,11,1,false).Reject();
    {
        Fixture::Display target(f,11,1,true);
        CHECK(!target.translated); // the live camera already is the endpoint
        Matrix sampled{};
        CHECK(!target.scene.Sample(f.child->Transform,&sampled)); // no laser/implicit endpoint
        const auto pair=target.Expect(8);
        CHECK(pair.id==source.id && pair.previous==source.previous && pair.current==source.current);
        f.child->Transform[3]=9;
        target.Reject(); // changed after sealing
        f.child->Transform[3]=8;
        target.Expect(8);
    }
    // Binding and endpoint admission are scoped to one scene.
    Fixture::Display(f,11,1,false).Reject();
    f.Set(4,9);
    Fixture::Display(f,11,1,true).Reject(); // same tick revised during extraction
}

void Scene_Collisions() {
    Fixture f;
    f.Seed();
    const auto address=reinterpret_cast<std::uintptr_t>(f.layer.Transform);
    const auto* other=reinterpret_cast<const void*>(address^((1ull<<18)|(1ull<<4)));
    CHECK(other!=f.layer.Transform && motion::Index(other)==motion::Index(f.layer.Transform));
    const auto version=motion::Scene_Birth(f.layer.Transform);
    motion::Created(other);
    CHECK(motion::Scene_Birth(f.layer.Transform)==version);
    f.Set(8,16);
    {
        Fixture::Display frame(f,12,.5f,false);
        CHECK(frame.translated && frame.visual==At(6));
        frame.Expect(12);
    }
    // A callback replaces the scene after observing the camera, before
    // capturing any object. All captured objects belong to the new birth.
    f.Set(12,24);
    {
        Fixture::Display replaced(f,13,.5f,false,true,true);
        CHECK(replaced.translated && !replaced.scene.Main_Pass());
        replaced.Reject();
    }
    CHECK(motion::Scene_Birth(f.layer.Transform)!=version);
    Fixture::Display(f,13,1,true).Reject();
    auto map=std::make_unique<motion::Scene_Births>();
    unsigned filled=0;
    for (std::uintptr_t i=16;filled<=map->probes;i+=16) {
        if (map->Slot(i)!=0) continue;
        auto* key=reinterpret_cast<const void*>(i);
        CHECK(!map->Find(key,false));
        auto* result=map->Find(key,true);
        CHECK(bool(result)==(filled<map->probes));
        CHECK(result==map->Find(key,false));
        ++filled;
    }
}

void Cuts() {
    for (int reason=0;reason<5;++reason) {
        Fixture f;
        f.Seed();
        if (reason==0) f.camera.Projection[0]=2;
        if (reason==1) f.Set(5,8); // live input changed during the same tick
        if (reason==2) rigid::Reset();
        if (reason==3) motion::Created(f.layer.Transform);
        Fixture::Display(f,11,1,true,reason!=4).Reject();
    }
    Fixture f;
    f.Seed();
    Fixture::Display(f,13,1,true).Reject(); // dropped extraction
}

void Lifetime() {
    for (int kind=0;kind<5;++kind) {
        Fixture f;
        const auto source=f.Seed();
        Fixture::Display target(f,11,1,true);
        CHECK(target.Expect(8).id==source.id);
        switch (kind) {
        case 0:
            f.child->Set_Attachment_Parent(&*f.parent); // same parent, new bone
            break;
        case 1:
            f.parent.reset();
            target.Reject(); // a cached parent address cannot be dereferenced
            f.parent.emplace();
            break;
        case 2:
            f.child.reset();
            f.child.emplace();
            f.child->Parent=&*f.parent;
            f.child->Transform[3]=8;
            break;
        case 3:
            motion::Invalidate(f.layer.Transform);
            break;
        case 4:
            rigid::Reset(); // a live lease cannot revive its previous generation
            break;
        }
        target.Reject();
    }
    Fixture f;
    f.Seed();
    f.child->Set_Attachment_Parent(&f.layer);
    Fixture::Display(f,11,1,true).Reject();
}

void Qualified_Children() {
    using namespace tick_transforms;
    Fixture f;
    f.parent->Set_Attachment_Parent(&f.layer);
    Id prior=0;
    for (unsigned n=1;n<=4;++n) {
        f.Set(float(n),float(n*2));
        Tick t(&f.mode,rigid::epoch,n,n-1);
        const auto id=t.Root(f.parent->Transform,&f.layer);
        CHECK(id);
        const int bone=n==4 ? 9 : 7;
        if (n!=3) t.Write(f.child->Transform,&*f.parent);
        t.Child(f.child->Transform,&*f.parent,id,bone);
        CHECK(t.Publish(&f.mode,rigid::epoch,n,n));
        Render scope(&f.mode,rigid::epoch,n);
        auto k=Key::Read(f.child->Transform,&*f.parent);
        k.root=id;
        k.bone=bone;
        const auto* v=scope.Current()->Find(k);
        CHECK(v && (!prior || (v->id==prior)==(n!=4)));
        CHECK(v->previous[3]==(n==2 ? 2.f : float(2*n)));
        prior=v->id;
        Binding active(f.context.get(),&*f.parent,&f.layer,&*f.child,bone);
        if (n==1) { Fixture::Display(f,n,1,false).Reject(); continue; }
        {
            Binding wrong(f.context.get(),&*f.parent,&f.layer,&*f.child,bone+1);
            Fixture::Display(f,n,1,false).Reject();
        }
        ++f.parent->Transform[3];
        Fixture::Display(f,n,1,false).Reject();
        --f.parent->Transform[3];
        const auto pair=Fixture::Display(f,n,1,false).Expect(float(2*n));
        CHECK(pair.id==prior);
        if (n==4) {
            motion::Invalidate(f.layer.Transform);
            Fixture::Display(f,n,1,false).Reject();
        }
    }
}

void Sky_Children() {
    using namespace tick_transforms;
    Fixture f;
    f.parent->Set_Attachment_Parent(&f.layer);
    for (unsigned n=1;n<=3;++n) {
        f.Set(float(n),6);
        Tick t(&f.mode,rigid::epoch,n,n-1);
        CHECK(t.Begin_Sky(&f.layer,motion::Scene_Birth(f.layer.Transform),2));
        const auto id=t.Root(f.parent->Transform,&f.layer);
        t.Child(f.child->Transform,&*f.parent,id,7);
        CHECK(t.Publish(&f.mode,rigid::epoch,n,n));
        Render scope(&f.mode,rigid::epoch,n);
        Binding active(f.context.get(),&*f.parent,&f.layer,&*f.child,7);
        if (n==1) { Fixture::Display(f,n,.5f,false).Reject(); continue; }
        {
            Fixture::Display d(f,n,.5f,false);
            CHECK(d.scene.Sky_Layer() && d.Expect(6).Fixed_Sky());
        }
        ++f.child->Transform[3];
        Fixture::Display(f,n,1,false).Reject();
        --f.child->Transform[3];
    }
}

void Sky_Lifetime_Collisions() {
    using namespace tick_transforms;
    for (bool parent:{false,true}) {
        Fixture f;
        f.parent->Set_Attachment_Parent(&f.layer);
        f.child->Flags[1]=0;
        const auto* rows=f.child->Transform;
        const auto* owner=f.parent->Transform;
        auto routes=std::make_unique<mesh_batch::Index>();
        const mesh_batch::Attachment link{1,3,2};
        auto* parts=routes->Reserve(rows,1,link);
        CHECK(parts);
        routes->Set(*parts,{17,3},8);
        for (unsigned n=1;n<=2;++n) {
            f.Set(float(n),6);
            Tick tick(&f.mode,rigid::epoch,n,n-1);
            CHECK(tick.Begin_Sky(&f.layer,motion::Scene_Birth(f.layer.Transform),2));
            const auto root=tick.Root(owner,&f.layer);
            CHECK(root);
            tick.Child(rows,&*f.parent,root,2);
            CHECK(tick.Publish(&f.mode,rigid::epoch,n,n));
            Render scope(&f.mode,rigid::epoch,n);
            if (n==1) {
                Binding bind(f.context.get(),&*f.parent,&f.layer,&*f.child,2,1);
                Fixture::Display(f,n,.5f,false).Reject();
                continue;
            }
            const auto* key=parent ? owner : rows;
            const auto address=reinterpret_cast<std::uintptr_t>(key);
            const auto* other=reinterpret_cast<const void*>(address^((1ull<<18)|(1ull<<4)));
            CHECK(other!=rows && other!=owner && motion::Index(other)==motion::Index(key));
            const auto version=motion::Transform_Birth(key);
            Id first=0;
            {
                Binding bind(f.context.get(),&*f.parent,&f.layer,&*f.child,2,1);
                Fixture::Display d(f,n,.5f,false);
                const auto pose=d.Expect(6);
                CHECK(pose.Fixed_Sky());
                first=pose.id;
                motion::Invalidate(other);
                CHECK(motion::Transform_Birth(key)==version && d.Expect(6).id==first);
            }
            // Recollect on the same tick, including fresh key qualification.
            Binding bind(f.context.get(),&*f.parent,&f.layer,&*f.child,2,1);
            Fixture::Display next(f,n,1.f,false);
            CHECK(next.Expect(6).id==first && routes->Route(rows,1,link)==parts);
            motion::Invalidate(key);
            CHECK(motion::Transform_Birth(key)!=version);
            next.Reject();
            if (!parent) CHECK(!routes->Route(rows,1,link));
        }
    }
    // Exhaust the probe range. The third address stays on the coarse
    // counter and an invalidation cannot evict either resident.
    motion::Birth_Table<1,2> tiny;
    float a[12]{},b[12]{},c[12]{};
    CHECK(tiny.Find(a,true) && tiny.Find(b,true) && !tiny.Find(c,true));
    const auto before=tiny.Read(c);
    motion::Invalidate(c);
    CHECK(tiny.Read(c)!=before && !tiny.Find(c,true));
    CHECK(!tiny.Read(a) && !tiny.Read(b));
}

void Sky_Rejections() {
    using namespace tick_transforms;
    Fixture f;
    f.parent->Set_Attachment_Parent(&f.layer);
    for (unsigned n=1;n<=4;++n) {
        f.Set(float(n),float(n*3));
        Tick t(&f.mode,rigid::epoch,n,n-1);
        CHECK(t.Begin_Sky(&f.layer,motion::Scene_Birth(f.layer.Transform),2));
        const auto id=t.Root(f.parent->Transform,&f.layer);
        auto& page=journal->facing;
        page.entries[0]={};
        auto& entry=page.entries[0];
        entry.key=Key::Read(f.child->Transform,&*f.parent);
        entry.key.root=id;
        entry.key.bone=7;
        entry.ready=true;
        page.count=1;
        CHECK(t.Publish(&f.mode,rigid::epoch,n,n));
        Render scope(&f.mode,rigid::epoch,n);
        Binding active(f.context.get(),&*f.parent,&f.layer,&*f.child,7,0);
        CHECK(active.Facing()==&entry);
        auto& recipe=active.facing;
        recipe={};
        recipe.kind=7;
        recipe.axis[2]=1;
        recipe.offset=2;
        recipe.light[0]=1;
        recipe.view[3]=float(n*3);
        recipe.view[5]=1;
        active.facing_root=id;
        if (n<=2) {
            // A rejected numeric proposal must not blend the last eye
            // position into a fractional display.
            Fixture::Display(f,n,.5f,false).Reject();
            continue;
        }
        CHECK(recipe.Expand(f.child->Transform));
        rigid::World world;
        rigid::Frame frame(true,&f.mode,n,.5f,0,true);
        rigid::Scene scene(f.context.get(),&f.layer);
        scene.Capture(f.context.get(),&*f.child,f.child->Transform);
        {
            Binding other(f.context.get(),&*f.parent,&f.layer,&*f.child,7,n==4 ? 1 : 0);
            other.facing=recipe;
            other.facing_root=id;
            scene.Capture(f.context.get(),&*f.child,f.child->Transform);
        }
        scene.Submit(f.context.get(),f.camera);
        Pose pair{};
        Id identity=0;
        Matrix sampled{};
        sky_facing::Recipe sealed{};
        CHECK(!scene.Sample(f.child->Transform,&sampled,&identity,&pair));
        CHECK(scene.Sample(f.child->Transform,&sampled,&identity,&pair,0,&sealed)==(n==3));
        if (n==3) {
            CHECK(pair.facing && sealed.kind==7 && (identity>>60)==4);
            CHECK(!std::memcmp(sampled.row,f.child->Transform,sizeof sampled));
        }
    }
}

void Frozen_Tasks() {
    Fixture f;
    const auto expected=f.Seed();
    auto& context=*f.context;
    for (auto& b:context.Lists) b.Sentinel.Next=b.Sentinel.Prev=&b.Sentinel;
    auto& b=context.Lists[0];
    Mesh_Render_Task task{};
    Mesh_Geometry mesh{};
    float sh[27]{};
    task.Base.VTable=&mesh;
    task.Base.Task=&*f.child;
    task.Base.Argument=&f.child->World_Bounds;
    task.Base.SelectedContext=sh;
    task.Mesh=&mesh;
    task.Matrix=reinterpret_cast<const std::uint32_t*>(f.child->Transform);
    Render_Context_Node node{&b.Sentinel,&b.Sentinel,{nullptr,&task,nullptr}};
    b.Sentinel.Next=b.Sentinel.Prev=&node;
    b.Count=9000;
    const auto* live=task.Matrix;
    mesh_inputs::Frame inputs;
    CHECK(!inputs.Seal(context,&mesh,1) && task.Matrix==live);
    auto extra=std::make_unique<Render_Context_Node[]>(b.Count-1);
    Render_Task unrelated{};
    for (unsigned i=0;i<b.Count-1;++i) {
        extra[i].Next=i+2==b.Count ? &b.Sentinel : extra.get()+i+1;
        extra[i].Links[1]=&unrelated;
    }
    node.Next=extra.get();
    {
        mesh_inputs::Frame mixed;
        CHECK(mixed.Seal(context,&mesh,1) && task.Matrix!=live);
        CHECK(mesh_inputs::Frame::Resolve(&task,task.Matrix));
        task.Matrix=live;
        task.Base.Argument=&f.child->World_Bounds;
        task.Base.SelectedContext=sh;
    }
    unrelated.VTable=&mesh;
    CHECK(!inputs.Seal(context,&mesh,1) && task.Matrix==live);
    node.Next=&b.Sentinel;
    b.Count=1;
    {
        mesh_inputs::Frame skin;
        mesh.Skin_Indices[16]=1;
        CHECK(skin.Seal(context,&mesh,1) && task.Matrix==live);
        mesh.Skin_Indices[16]=0;
    }
    {
        mesh_inputs::Frame sky,nested;
        auto tape=std::make_unique<frames::Tape>();
        tape->serial=9;
        frames::capturing=tape.get();
        auto earlier=std::make_shared<mesh_inputs::Sky_Page>();
        tape->sky_geometry=earlier;
        CHECK(!sky.Seal_Sky(context,&mesh,0,nullptr));
        CHECK(!sky.Seal_Sky(context,&mesh,10,nullptr,earlier));
        CHECK(!sky.Seal_Sky(context,&mesh,9,nullptr,std::make_shared<mesh_inputs::Sky_Page>()));
        // A rejected visit takes no new reference to the first visit's pins.
        CHECK(sky.Seal_Sky(context,&mesh,9,nullptr) && task.Matrix!=live);
        CHECK(earlier.use_count()==2 && tape->sky_geometry==earlier);
        frames::capturing=nullptr;
        CHECK(!nested.Seal_Sky(context,&mesh,10,nullptr));
        CHECK(!mesh_inputs::Frame::Current(9) && mesh_inputs::Frame::Resolve(&task,task.Matrix));
        sh[26]=12;
        CHECK(static_cast<const float*>(task.Base.SelectedContext)[26]==0);
        task.Matrix=live;
        task.Base.Argument=&f.child->World_Bounds;
        task.Base.SelectedContext=sh;
    }
    Fixture::Display display(f,11,1,true);
    sh[26]=9;
    f.child->World_Bounds.Extent[2]=7;
    CHECK(inputs.Seal(context,&mesh,1));
    CHECK(task.Matrix!=live && task.Base.SelectedContext!=sh && task.Base.Argument!=&f.child->World_Bounds);
    CHECK(!mesh_inputs::Frame::Resolve(&mesh,task.Matrix));
    CHECK(!mesh_inputs::Frame::Resolve(&task,task.Matrix+1));
    CHECK(!mesh_inputs::Frame::Resolve(&task,live));
    const auto* item=mesh_inputs::Frame::Resolve(&task,task.Matrix);
    CHECK(item && item->key==reinterpret_cast<std::uintptr_t>(live));
    CHECK(mesh_inputs::Frame::Current(1)==&inputs && !mesh_inputs::Frame::Current(2));
    CHECK(inputs.Inspect(task)==item);
    auto clone=task;
    CHECK(!inputs.Inspect(clone));
    task.Base.SelectedContext=sh;
    CHECK(!inputs.Inspect(task));
    task.Base.SelectedContext=nullptr;
    CHECK(!inputs.Inspect(task));
    task.Base.SelectedContext=clone.Base.SelectedContext;
    task.Base.Argument=&f.child->World_Bounds;
    CHECK(!inputs.Inspect(task));
    task.Base.Argument=clone.Base.Argument;
    CHECK(inputs.Inspect(task)==item);
    sh[26]=-1;
    f.child->World_Bounds.Extent[2]=-1;
    f.child->Transform[3]=-1;
    display.Reject();
    Matrix output{};
    Pose pair{};
    CHECK(display.scene.Sample(task.Matrix,&output,nullptr,&pair,item->key));
    CHECK(pair.id==expected.id && output==At(8));
    CHECK(static_cast<float*>(task.Base.SelectedContext)[26]==9);
    CHECK(static_cast<float*>(task.Base.Argument)[5]==7);
    try {
        mesh_inputs::Frame nested;
        CHECK(nested.Seal(context,&mesh,2));
        CHECK(mesh_inputs::Frame::Resolve(&task,task.Matrix)==item);
        throw 1;
    } catch (int) {}
    f.child.reset();
    CHECK(!display.scene.Sample(task.Matrix,&output,nullptr,&pair,item->key));
    CHECK(!std::memcmp(task.Matrix,&expected.current,sizeof(Matrix)));
    rigid::Reset();
    CHECK(mesh_inputs::Frame::Resolve(&task,task.Matrix)==item);
}

void Published_Tick() {
    Fixture f;
    f.Publish(10);
    Fixture::Display(f,10,1,false).Reject();
    f.Set(4,8);
    f.Publish(11);
    const auto direct=Fixture::Display(f,11,1,false).Expect(8);
    CHECK((direct.id&tick_transforms::tag) && direct.previous==At(0));
    CHECK(Fixture::Display(f,11,1,true).Expect(8).id==direct.id);
}
}

static void Check_Batches() {
    using mesh_batch::Arena;
    auto index=std::make_shared<mesh_batch::Index>();
    int owner=0,other=1;
    alignas(16) float matrix[12]{};
    const mesh_batch::Attachment link{1,3,7};
    CHECK(!index->Reserve(matrix,0,link) && !index->Reserve(matrix,513,link));
    CHECK(!index->Reserve(matrix,1,{2,2,0}));
    auto* parts=index->Reserve(matrix,2,link);
    CHECK(parts && !parts[0].Matches(0));
    index->Set(parts[0],{17,3},8);
    index->Set(parts[1],{19,5},12);
    CHECK(!parts[1].Matches(12));
    index->Set(parts[1],{19,5},11);
    CHECK(parts[1].mask==(1u<<11) && parts[0].mask==(1u<<8));
    CHECK(!index->Route(matrix,1,link) && !index->Route(matrix,2,{1,3,8}) &&
          !index->Route(matrix,2,{0,3,7}) && !index->Route(matrix,2,{1,4,7}));
    CHECK(!index->Find(matrix,0,1).geometry && !index->Find(matrix,2,2).geometry);
    CHECK(!Arena::Allocate(&owner,matrix,0,2,true));
    {
        Arena arena;
        arena.Begin(&owner,7,index);
        unsigned phases[]={8,11};
        auto validate=[&](unsigned i,const auto& part){return part.Matches(phases[i]);};
        CHECK(!Arena::Route(&other,matrix,2,link,true,validate));
        CHECK(!Arena::Route(&owner,matrix,2,link,false,validate));
        phases[1]=8;
        CHECK(!Arena::Route(&owner,matrix,2,link,true,validate));
        phases[1]=11;
        auto* route=Arena::Route(&owner,matrix,2,link,true,validate);
        CHECK(route==parts);
        auto* first=Arena::Allocate(&owner,matrix,0,2,true,route);
        auto* extra=Arena::Allocate(&owner,matrix,1,2,false);
        CHECK(first && extra && first!=extra);
        CHECK(!Arena::Retire(&owner) && !Arena::Retire(static_cast<char*>(first)+1));
        CHECK(!Arena::Lookup(&other,first,7,index.get()).geometry);
        CHECK(!Arena::Lookup(&owner,first,8,index.get()).geometry);
        CHECK(!Arena::Lookup(&owner,first,7,nullptr).geometry);
        CHECK(Arena::Lookup(&owner,first,7,index.get()).material==3);
        CHECK(Arena::Lookup(&owner,extra,7,index.get()).geometry==19);
        CHECK(!Arena::Lookup(&owner,extra,7,index.get()).material);
        {
            Arena nested;
            nested.Begin(&other,8,index);
            CHECK(!Arena::Allocate(&other,matrix,1,2,true));
        }
        CHECK(Arena::Retire(first) && !Arena::Lookup(&owner,first,7,index.get()).geometry);
        CHECK(Arena::Retire(extra));
        for (unsigned i=2;i<2048;++i) {
            auto* row=Arena::Allocate(&owner,matrix,1,2,true);
            CHECK(row && Arena::Retire(row));
        }
        CHECK(!Arena::Allocate(&owner,matrix,1,2,true));
    }
    {
        Arena arena;
        arena.Begin(&owner,9,index);
        CHECK(Arena::Retire(Arena::Allocate(&owner,matrix,0,2,true)));
        motion::Invalidate(matrix);
        CHECK(!index->Route(matrix,2,link));
        CHECK(!Arena::Allocate(&owner,matrix,0,2,true));
    }
}

int main() {
    motion::tracking.store(true,std::memory_order_relaxed);
    Check_Batches();
    Endpoints();
    Scene_Collisions();
    Cuts();
    Lifetime();
    Published_Tick();
    Qualified_Children();
    Sky_Children();
    Sky_Lifetime_Collisions();
    Sky_Rejections();
    Frozen_Tasks();
    CHECK(!rigid::active && !rigid::history && !rigid::in_world);
    std::puts("Translated endpoint admission, same-tick history and renderable lifetime passed");
}
