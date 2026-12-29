// Standalone MSVC x64 C++20. Use the actual Scene, queue, histories, birth
// counters, attachment invalidation and Renderable destructor. Stub unrelated
// renderer services so no game startup or graphics device is required.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "game/render/rigid_scene.hpp"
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
        Display(Fixture& fixture,unsigned tick,float alpha,bool bind,bool observe=true)
            : f(fixture),frame(true,&f.mode,tick,alpha,0,true),scene(f.context.get(),&f.layer) {
            CHECK(rigid::active==&scene);
            const auto original=f.camera;
            translated=observe && scene.Visual_Camera(f.camera,visual);
            if (bind) scene.Bind_Translated_View();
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

int main() {
    Endpoints();
    Cuts();
    Lifetime();
    Published_Tick();
    CHECK(!rigid::active && !rigid::history && !rigid::in_world);
    std::puts("Translated endpoint admission, same-tick history and renderable lifetime passed");
}
