// Standalone MSVC x64 C++20. Exercise the real pose queue and paid tick scopes.
// Fixture arrays are stack-owned, so the game allocator must never be involved.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "game/anim/pose_publication.hpp"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <thread>
#include <initializer_list>

#include "clip_fixture.hpp"
namespace engine::animation {
Skeleton_Constants::~Skeleton_Constants()=default;
void Skeleton_Constants::operator delete(void*) noexcept { std::abort(); }
Skeleton::~Skeleton()=default;
}

namespace {
using namespace engine::animation;
using namespace engine::graphics::tick_transforms;
using poses::publication;

void Check(bool ok,int line) {
    if (ok) return;
    std::fprintf(stderr,"Pose publication check failed at line %d\n",line);
    std::abort();
}
#define CHECK(x) Check(bool(x),__LINE__)

Bone_Matrix At(float x) { return {{{1,0,0,x},{0,1,0,0},{0,0,1,0}}}; }
bool Same(const Bone_Matrix& m,float x) {
    const auto expected=At(x);
    return !std::memcmp(&m,&expected,sizeof m);
}
struct Rig {
    std::uint16_t parents[3]{0xffff,0,1};
    Bone_Matrix local[3]{At(99),At(4),At(7)};
    Bone_Matrix inverse[3]{At(98),At(-2),At(-10)};
    Skeleton_Constants constants;
    Rig() {
        constants.Parents={parents,parents+3,parents+3};
        constants.Local={local,local+3,local+3};
        constants.Inverse_Bind={inverse,inverse+3,inverse+3};
    }
};
struct Model {
    Bone_Matrix root;
    Bone_Matrix world[3]{},palette[3]{At(123),{},{}};
    std::uint8_t flags[3]{0x82,0x81,0x84};
    Skeleton s;
    Model(Rig& rig,float x) : root(At(x)) {
        s.Constants=&rig.constants;
        s.Count=3;
        s.Flags={flags,flags+3,flags+3};
        s.Matrices[0]={world,world+3,world+3};
        s.Matrices[1]={palette,palette+3,palette+3};
    }
    float* Rows() { return root.Row[0]; }
    void CheckPose(float x) const {
        CHECK(Same(world[0],x) && Same(world[1],x+4) && Same(world[2],x+11));
        CHECK(Same(palette[0],123) && Same(palette[1],x+2) && Same(palette[2],x+1));
        CHECK(flags[0]==0x82 && flags[1]==0x85 && flags[2]==0x80);
    }
};
struct Scene {
    int mode{};
    std::byte layer[128]{};
    Rig rig;
    Model a{rig,10},b{rig,20},unsupported{rig,30};
    static constexpr unsigned epoch=9;
    void Publish(unsigned sync,bool verify=false,bool capture=true) {
        Tick tick(&mode,epoch,sync,sync-1,true);
        if (capture) publication.Begin(sync,verify);
        unsupported.flags[1]|=2;
        for (auto* model:{&a,&b,&unsupported}) {
            auto* rows=model->Rows();
            tick.Write(rows,layer);
            const auto id=tick.Root(rows,layer);
            CHECK(id);
            if (capture) publication.Capture(id,&model->s,rows);
        }
        CHECK(tick.Publish(&mode,epoch,sync,sync));
        if (capture) publication.Publish();
        unsupported.flags[1]&=std::uint8_t(~2u);
    }
};
poses::Result Await(const Skeleton& s,const float* paid) {
    const auto until=std::chrono::steady_clock::now()+std::chrono::seconds(3);
    while (std::chrono::steady_clock::now()<until) {
        if (auto result=publication.Lookup(s,paid)) return result;
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    std::fprintf(stderr,"Timed out waiting for a valid paid pose\n");
    std::abort();
}
void Adoption(Scene& scene) {
    auto& a=scene.a;
    auto& b=scene.b;
    scene.Publish(1);
    Render render(&scene.mode,scene.epoch,1);
    CHECK(render.Current());
    const float* paid=nullptr;
    {
        Evaluation first(a.Rows(),scene.layer);
        CHECK(!publication.Lookup(a.s,a.Rows()));
        paid=Evaluation::Select(a.Rows());
        CHECK(paid!=a.Rows() && Evaluation::Selected(paid));
        const auto result=Await(a.s,paid);
        CHECK(!result.verify);
        result.Commit(a.s);
        a.CheckPose(10);
        CHECK(!publication.Lookup(b.s,paid));
        CHECK(!publication.Lookup(a.s,a.Rows()));
        {
            Evaluation nested(b.Rows(),scene.layer);
            CHECK(!publication.Lookup(a.s,paid));
            const auto* other=Evaluation::Select(b.Rows());
            auto second=publication.Lookup(b.s,other);
            CHECK(second);
            second.Commit(b.s);
            b.CheckPose(20);
        }
        {
            Render nested(&scene.mode,scene.epoch,1);
            CHECK(!publication.Lookup(a.s,paid));
        }
        CHECK(publication.Lookup(a.s,paid));
    }
    CHECK(!publication.Lookup(a.s,paid));
    Evaluation unsupported(scene.unsupported.Rows(),scene.layer);
    CHECK(!publication.Lookup(scene.unsupported.s,Evaluation::Select(scene.unsupported.Rows())));
}

void Revalidation(Scene& scene) {
    auto& a=scene.a;
    auto& rig=scene.rig;
    scene.Publish(2);
    Render render(&scene.mode,scene.epoch,2);
    Evaluation eval(a.Rows(),scene.layer);
    const auto* paid=Evaluation::Select(a.Rows());
    Await(a.s,paid);
    const auto lookup=[&] { return publication.Lookup(a.s,paid); };
    rig.parents[2]=0;
    CHECK(!lookup());
    rig.parents[2]=1;
    rig.local[1].Row[1][0]=-0.f;
    CHECK(!lookup());
    rig.local[1].Row[1][0]=0.f;
    rig.inverse[2]=At(-11);
    CHECK(!lookup());
    rig.inverse[2]=At(-10);
    Rig copy;
    a.s.Constants=&copy.constants;
    CHECK(!lookup());
    a.s.Constants=&rig.constants;
    a.flags[2]|=2;
    CHECK(!lookup());
    a.flags[2]&=std::uint8_t(~2u);
    a.s.Animation=&rig.constants;
    CHECK(!lookup());
    a.s.Animation=nullptr;
    --a.s.Matrices[1].Last;
    CHECK(!lookup());
    ++a.s.Matrices[1].Last;
    const auto controls=_mm_getcsr();
    _mm_setcsr(controls^_MM_ROUND_DOWN);
    CHECK(!lookup());
    _mm_setcsr(controls);
    CHECK(lookup());
    publication.Invalidate();
    CHECK(!lookup());
}

void Verification(Scene& scene) {
    auto& a=scene.a;
    scene.Publish(3,true);
    Render render(&scene.mode,scene.epoch,3);
    Evaluation eval(a.Rows(),scene.layer);
    auto result=Await(a.s,Evaluation::Select(a.Rows()));
    CHECK(result.verify);
    a.CheckPose(10);
    result.Commit(a.s);
    auto mismatch=[&] {
        try { result.Commit(a.s); }
        catch (const std::runtime_error&) { return true; }
        return false;
    };
    a.world[1]=At(77);
    CHECK(mismatch());
    a.world[1]=At(14);
    a.palette[1]=At(77);
    CHECK(mismatch());
    a.palette[1]=At(12);
    a.flags[1]^=4;
    CHECK(mismatch());
    a.flags[1]^=4;
    result.Commit(a.s);
    a.CheckPose(10);
}

void Lifetime(Scene& scene) {
    auto& a=scene.a;
    scene.Publish(4);
    {
        Render render(&scene.mode,scene.epoch,4);
        Evaluation eval(a.Rows(),scene.layer);
        a.root=At(11);
        CHECK(Evaluation::Select(a.Rows())==a.Rows() && !publication.Lookup(a.s,a.Rows()));
        a.root=At(10);
        Await(a.s,Evaluation::Select(a.Rows()));
    }
    {
        Render render(&scene.mode,scene.epoch,4);
        Evaluation eval(a.Rows(),scene.layer);
        engine::graphics::motion::Created(a.Rows());
        CHECK(Evaluation::Select(a.Rows())==a.Rows() && !publication.Lookup(a.s,a.Rows()));
    }
    scene.Publish(5);
    {
        Render outer(&scene.mode,scene.epoch,5);
        Evaluation eval(a.Rows(),scene.layer);
        const auto* paid=Evaluation::Select(a.Rows());
        Await(a.s,paid);
        const auto id=Evaluation::Selected(paid);
        // A new tick may have the same root ID, skeleton and bytes.
        // An old batch still cannot be used under the new serial.
        scene.Publish(6,false,false);
        CHECK(!outer.Current());
        Render current(&scene.mode,scene.epoch,6);
        Evaluation now(a.Rows(),scene.layer);
        const auto* next=Evaluation::Select(a.Rows());
        CHECK(id && Evaluation::Selected(next)==id && !publication.Lookup(a.s,next));
    }
    scene.Publish(7);
    {
        Render old(&scene.mode,scene.epoch,7);
        Evaluation eval(a.Rows(),scene.layer);
        Await(a.s,Evaluation::Select(a.Rows()));
        scene.Publish(7);
        CHECK(!old.Current() && Evaluation::Select(a.Rows())==a.Rows());
        Render current(&scene.mode,scene.epoch,7);
        Evaluation now(a.Rows(),scene.layer);
        const auto* paid=Evaluation::Select(a.Rows());
        Await(a.s,paid);
        publication.Reset();
        CHECK(!publication.Lookup(a.s,paid));
        Reset();
        CHECK(!current.Current() && Evaluation::Select(a.Rows())==a.Rows());
    }
    // Cancellation may run while the worker still owns the packet.
    scene.Publish(8);
    publication.Reset();
    Reset();
    scene.Publish(9);
    Render current(&scene.mode,scene.epoch,9);
    Evaluation now(a.Rows(),scene.layer);
    auto result=Await(a.s,Evaluation::Select(a.Rows()));
    result.Commit(a.s);
    a.CheckPose(10);
}

// Both identities use the native transform offset. No hierarchy or child
// method is callable, including when the attachment cannot be adopted.
struct Mesh_Stub {
    void** Table;
    const void* Parent;
    unsigned char Flags[3]{};
    std::byte padding[0x25]{};
    float Transform[12]{};
};
struct Attachment_Stub { int Bone; Mesh_Stub* Object; };
struct Hierarchy_Stub {
    void** Table;
    const void* Parent;
    unsigned char Flags[3]{0x20};
    std::byte padding[0x25]{};
    float Transform[12]{};
    engine::animation::Skeleton* Skeleton=nullptr;
    struct List { Attachment_Stub *First,*Last,*End; } Children{};
    int Mode=0;
    float FrameA=0;
    void *Before_Render=nullptr,*ClipA=nullptr,*ClipB=nullptr;
};
static_assert(offsetof(Mesh_Stub,Transform)==0x38 && offsetof(Hierarchy_Stub,Transform)==0x38);

void Attachments(Scene& scene) {
    using engine::graphics::collision_children::mesh_table;
    auto& pose=scene.a;
    pose.flags[0]=pose.flags[1]=pose.flags[2]=1;
    void* table[1]{};
    auto* old_table=mesh_table.exchange(table);
    Hierarchy_Stub model{table,scene.layer};
    model.Skeleton=&pose.s;
    Mesh_Stub other{table,&model},child{table,&model};
    Attachment_Stub links[]={{1,&other},{2,&child}};
    model.Children={links,links+2,links+2};
    constexpr int bone=2;
    constexpr unsigned ordinal=1;
    enum class Case { Paid, Cut, Recycled, Reordered, Override, Reset, Reevaluate, Skip, Late, Verify };
    auto step=[&](unsigned sync,float x,float prior,Case test) -> Id {
        const auto root=At(x);
        std::memcpy(model.Transform,&root,sizeof root);
        Id id;
        {
            Tick tick(&scene.mode,scene.epoch,sync,sync-1,true);
            publication.Begin(sync,test==Case::Verify);
            // A changed root seen only by the final walk breaks continuity.
            if (test!=Case::Cut) tick.Write(model.Transform,scene.layer);
            id=tick.Root(model.Transform,scene.layer);
            CHECK(id);
            publication.Capture_Model(id,model);
            CHECK(tick.Publish(&scene.mode,scene.epoch,sync,sync));
            publication.Publish();
        }
        Render render(&scene.mode,scene.epoch,sync);
        CHECK(render.Current());
        Evaluation eval(model.Transform,scene.layer);
        const auto* paid=Evaluation::Select(model.Transform);
        CHECK(Evaluation::Selected(paid)==id);
        if (test==Case::Late || test==Case::Verify) {
            pose.world[0]=At(x);
            pose.world[1]=At(x+4);
            pose.world[2]=At(x+11);
            pose.palette[1]=At(x+2);
            pose.palette[2]=At(x+1);
        }
        if (test!=Case::Late) Await(pose.s,paid).Commit(pose.s);
        CHECK(Same(pose.world[bone],x+11));
        if (test==Case::Recycled) engine::graphics::motion::Created(child.Transform);
        auto key=Key::Read(child.Transform,&model);
        key.root=id;
        key.bone=bone;
        CHECK(!Prepared(key,ordinal));
        const unsigned index=test==Case::Reordered ? 0u : ordinal;
        if (test==Case::Override) pose.world[bone]=At(-72);
        const auto* rows=pose.world[bone].Row[0];
        eval.Bind(child.Transform,&model,bone,rows,index);
        std::memcpy(child.Transform,rows,sizeof child.Transform);
        CHECK(!Prepared(key,0));
        const auto* value=Prepared(key,ordinal);
        if (test==Case::Recycled || test==Case::Reordered || test==Case::Override) {
            CHECK(!value);
            return 0;
        }
        if (test==Case::Late) {
            CHECK(!value);
            value=journal->evaluated->Find(key);
            CHECK(value && (value->id>>61)==4);
        } else CHECK(value && (value->id>>61)==5);
        const auto from=At(prior+11),to=At(x+11);
        CHECK(!std::memcmp(value->previous,&from,sizeof from));
        CHECK(!std::memcmp(value->current,&to,sizeof to));
        auto stale=key;
        ++stale.parent_birth;
        CHECK(!Prepared(stale,ordinal));
        stale=key;
        ++stale.root;
        CHECK(!Prepared(stale,ordinal));
        stale=key;
        --stale.bone;
        CHECK(!Prepared(stale,ordinal));
        const auto identity=value->id;
        if (test==Case::Reevaluate) {
            Evaluation later(model.Transform,scene.layer);
            CHECK(Evaluation::Select(model.Transform)==paid);
            // No pose lookup during this evaluation, despite equal rows.
            later.Bind(child.Transform,&model,bone,rows,index);
            CHECK(!Prepared(key,ordinal) && journal->evaluated->Find(key));
            Await(pose.s,paid).Commit(pose.s);
            later.Bind(child.Transform,&model,bone,rows,index);
            CHECK(Prepared(key,ordinal)==value);
        }
        if (test==Case::Skip) {
            Evaluation again(model.Transform,scene.layer);
            CHECK(Evaluation::Select(model.Transform)==paid);
            pose.flags[1]|=8;
            Await(pose.s,paid).Commit(pose.s);
            again.Bind(child.Transform,&model,bone,nullptr,index);
            CHECK(!Prepared(key,ordinal));
            pose.flags[1]&=~8;
        }
        if (test==Case::Late) {
            using Skin=poses::Publication::Skin;
            model.Flags[0]&=~0x20;
            Bone_Matrix copy[3]{};
            CHECK(publication.Copy_Palette(model,copy)==Skin::Unpaid);
            publication.Late_Static(pose.s,paid);
            const auto until=std::chrono::steady_clock::now()+std::chrono::seconds(3);
            Skin status;
            do {
                status=publication.Copy_Palette(model,copy);
                CHECK(std::chrono::steady_clock::now()<until);
                if (status==Skin::Unpaid) std::this_thread::yield();
            } while (status==Skin::Unpaid);
            CHECK(status==Skin::Late && !std::memcmp(copy,pose.palette,sizeof copy));
            ++pose.world[1].Row[0][3];
            CHECK(publication.Copy_Palette(model,copy)==Skin::Changed);
            --pose.world[1].Row[0][3];
            ++pose.palette[1].Row[0][3];
            CHECK(publication.Copy_Palette(model,copy)==Skin::Rows);
            --pose.palette[1].Row[0][3];
            CHECK(publication.Copy_Palette(model,copy)==Skin::Late);
            publication.Revoke(&pose.s);
            CHECK(publication.Copy_Palette(model,copy)==Skin::Unpaid);
            model.Flags[0]|=0x20;
        }
        if (test==Case::Reset) {
            publication.Reset();
            Reset();
            CHECK(!render.Current() && !Prepared(key,ordinal));
        }
        return identity;
    };
    const auto first=step(10,10,10,Case::Paid);
    CHECK(step(11,20,10,Case::Paid)==first);
    step(12,60,60,Case::Cut);
    step(13,70,60,Case::Reset);
    step(14,80,80,Case::Paid);
    step(15,90,80,Case::Recycled);
    step(16,100,90,Case::Reordered);
    step(17,110,100,Case::Override);
    step(18,120,120,Case::Reevaluate);
    model.Before_Render=&other;
    using engine::graphics::tick_attachments::Pose_Binding;
    CHECK(Pose_Binding(model,ordinal,bone,&child));
    CHECK(!Pose_Binding(model,0,bone,&child));
    pose.flags[1]|=8;
    CHECK(!Pose_Binding(model,ordinal,bone,&child));
    pose.flags[1]&=~8;
    step(19,130,120,Case::Late);
    step(20,140,130,Case::Verify);
    step(21,150,140,Case::Skip);
    step(22,160,160,Case::Paid);
    Pose_Session session(true,false);
    RawAnimation clip;
    RawAnimationRecord records[2]{};
    clip.FrameCount=3;
    clip.Tracks={nullptr,records,2,2};
    float xyz[3][3]={{1,0,0},{5,0,0},{1,0,0}},scale[3]={1,1,1},rotation[4]={0,0,0,1};
    std::uint8_t mask=2;
    records[0].Aux70={3,0,&mask};
    for (auto& row:records) {
        row.Samples[0]={0,xyz,3,3};
        row.Samples[1]={0,scale,1,1};
        row.Samples[2]={0,rotation,1,1};
    }
    Pose_Session::Native(&clip,false);
    model.Mode=1;
    model.ClipA=&clip;
    model.FrameA=.25f;
    CHECK(Pose_Binding(model,ordinal,bone,&child));
    for (unsigned sync=23;sync<=24;++sync) {
        const bool verify=sync==24;
        Id id;
        {
            Tick tick(&scene.mode,scene.epoch,sync,sync-1,true);
            publication.Begin(sync,verify);
            tick.Write(model.Transform,scene.layer);
            id=tick.Root(model.Transform,scene.layer);
            publication.Capture_Model(id,model);
            CHECK(tick.Publish(&scene.mode,scene.epoch,sync,sync));
            publication.Publish();
        }
        Render render(&scene.mode,scene.epoch,sync);
        Playback playback{Token(reinterpret_cast<std::uintptr_t>(&clip)),Pose_Session::Generation(),
            std::bit_cast<unsigned>(model.FrameA)};
        Evaluation eval(model.Transform,scene.layer,playback);
        const auto* root=Evaluation::Select(model.Transform);
        CHECK(!publication.Lookup(pose.s,root));
        CHECK(!publication.Lookup(pose.s,root,&clip,.5f));
        pose.flags[1]|=2;
        CHECK(!publication.Lookup(pose.s,root,&clip,.25f));
        pose.flags[1]&=~2;
        const auto until=std::chrono::steady_clock::now()+std::chrono::seconds(3);
        poses::Result result;
        while (!(result=publication.Lookup(pose.s,root,&clip,.25f))) {
            CHECK(std::chrono::steady_clock::now()<until);
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
        CHECK(result.verify==verify && result.visibility && !result.visibility[0] && result.visibility[1]);
        if (verify) {
            pose.flags[1]|=4;
            bool caught=false;
            try { result.Commit(pose.s); } catch (const std::runtime_error&) { caught=true; }
            CHECK(caught);
            pose.flags[1]&=~4;
        }
        using Skin=poses::Publication::Skin;
        Bone_Matrix copy[3]{};
        const auto copy_skin=[&] { return publication.Copy_Palette(model,copy); };
        CHECK(copy_skin()==Skin::Unpaid);
        result.Commit(pose.s);
        model.Flags[0]|=0x20;
        CHECK(copy_skin()==Skin::Changed);
        model.Flags[0]&=~0x20;
        CHECK(copy_skin()==Skin::Ready && !std::memcmp(copy,pose.palette,sizeof copy));
        ++model.FrameA;
        CHECK(copy_skin()==Skin::Playback);
        --model.FrameA;
        for (auto& row:pose.palette) {
            row.Row[1][2]=-0.f;
            CHECK(copy_skin()==Skin::Rows);
            row.Row[1][2]=0.f;
        }
        CHECK(!std::memcmp(copy,pose.palette,sizeof copy));
        auto original=pose.s.Matrices[1];
        pose.s.Matrices[1]={copy,copy+3,copy+3};
        CHECK(copy_skin()==Skin::Changed);
        pose.s.Matrices[1]=original;
        model.Transform[3]+=1;
        CHECK(copy_skin()==Skin::Changed);
        model.Transform[3]-=1;
        publication.Revoke(&pose.s);
        CHECK(copy_skin()==Skin::Unpaid);
        result.Commit(pose.s);
        CHECK(copy_skin()==Skin::Ready);
        CHECK(Same(pose.world[2],164) && Same(pose.palette[2],154));
        CHECK((pose.flags[1]&4)==0 && (pose.flags[2]&4)==4);
        eval.Bind(child.Transform,&model,bone,pose.world[2].Row[0],ordinal);
        auto key=Key::Read(child.Transform,&model);
        key.root=id;
        key.bone=bone;
        const auto* value=Prepared(key,ordinal);
        CHECK(value && (value->id>>60)==11 && value->previous[3]==164);
        CHECK(Matches_Playback(key.matrix,playback));
        ++playback.frame;
        CHECK(!Matches_Playback(key.matrix,playback));
        Pose_Session::Invalidate();
        CHECK(copy_skin()==Skin::Playback);
        CHECK(!publication.Lookup(pose.s,root,&clip,.25f));
    }
    // Two instances share both authored rig and sampled tracks. Only
    // the sky instance copies the parent on a kind 6 or 7 billboard.
    for (unsigned kind:{0x30u,0x38u}) {
        const unsigned sync=kind==0x30 ? 25 : 26;
        pose.flags[2]=static_cast<std::uint8_t>(kind|5);
        auto& second=scene.b;
        std::memset(second.flags,5,sizeof second.flags);
        auto sibling=model;
        sibling.Children={};
        sibling.Skeleton=&second.s;
        sibling.Transform[3]=20;
        model.Flags[0]=sibling.Flags[0]=0x20;
        Id id;
        {
            Tick tick(&scene.mode,scene.epoch,sync,sync-1,true);
            publication.Begin(sync,false);
            id=tick.Root(model.Transform,scene.layer);
            publication.Capture_Model(id,model,true);
            publication.Capture_Model(tick.Root(sibling.Transform,scene.layer),sibling,true);
            CHECK(tick.Publish(&scene.mode,scene.epoch,sync,sync));
            publication.Publish();
            CHECK(publication.Sky_Count()==2);
        }
        Render render(&scene.mode,scene.epoch,sync);
        Playback playback{Token(reinterpret_cast<std::uintptr_t>(&clip)),Pose_Session::Generation(),
                          std::bit_cast<unsigned>(model.FrameA)};
        Evaluation eval(model.Transform,scene.layer,playback);
        const auto* root=Evaluation::Select(model.Transform);
        const auto lookup=[&] { return publication.Lookup(pose.s,root,&clip,model.FrameA); };
        // Both sky instances must be available before the first render.
        // No polling or worker completion is required for these rows.
        const auto result=lookup();
        CHECK(result && !result.verify && result.visibility && !result.visibility[0] && result.visibility[1]);
        result.Commit(pose.s);
        CHECK(Same(pose.world[1],162) && Same(pose.world[2],162) && Same(pose.palette[2],152));
        CHECK(pose.flags[2]==(kind|5));
        auto key=Key::Read(other.Transform,&model);
        key.root=id;
        key.bone=1;
        eval.Bind(other.Transform,&model,1,pose.world[1].Row[0],0);
        CHECK(Prepared(key,0));
        auto active=Key::Read(child.Transform,&model);
        active.root=id;
        active.bone=2;
        eval.Bind(child.Transform,&model,2,nullptr,1);
        CHECK(!Prepared(active,1));
        CHECK(!Pose_Binding(model,1,2,&child));
        Bone_Matrix copy[3]{};
        model.Flags[0]=0;
        CHECK(publication.Copy_Palette(model,copy)==poses::Publication::Skin::Ready);
        for (unsigned mutation:{8u,2u,128u,64u,kind}) {
            pose.flags[2]^=static_cast<std::uint8_t>(mutation);
            CHECK(!lookup());
            CHECK(publication.Copy_Palette(model,copy)==poses::Publication::Skin::Changed);
            pose.flags[2]^=static_cast<std::uint8_t>(mutation);
        }
        CHECK(lookup());
        Evaluation other_eval(sibling.Transform,scene.layer,playback);
        auto other_result=publication.Lookup(second.s,Evaluation::Select(sibling.Transform),&clip,model.FrameA);
        CHECK(other_result && Same(other_result.world[2],24) && Same(other_result.palette[2],14));
        Pose_Session::Invalidate();
        CHECK(!publication.Lookup(second.s,Evaluation::Select(sibling.Transform),&clip,model.FrameA));
    }
    pose.flags[2]=5;
    // A clean model has no outstanding evaluator or queued compute task.
    // Its immutable rows must still match the exact tick, model and playback.
    model.Flags[0]&=~0x20;
    using Skin=poses::Publication::Skin;
    Bone_Matrix saved[3]{};
    const auto copy=[&] { return publication.Copy_Palette(model,saved); };
    for (unsigned sync=27;sync<=28;++sync) {
        {
            Tick tick(&scene.mode,scene.epoch,sync,sync-1,true);
            publication.Begin(sync,true);
            tick.Write(model.Transform,scene.layer);
            const auto id=tick.Root(model.Transform,scene.layer);
            publication.Capture_Clean(id,model);
            CHECK(tick.Publish(&scene.mode,scene.epoch,sync,sync));
            publication.Publish();
        }
        Render render(&scene.mode,scene.epoch,sync);
        CHECK(copy()==Skin::Sealed && !std::memcmp(saved,pose.palette,sizeof saved));
        model.Flags[0]|=0x20;
        CHECK(copy()==Skin::Unpaid);
        model.Flags[0]&=~0x20;
        ++model.FrameA;
        CHECK(copy()==Skin::Unpaid);
        --model.FrameA;
        pose.palette[1].Row[1][2]=-0.f;
        CHECK(copy()==Skin::Unpaid);
        pose.palette[1].Row[1][2]=0.f;
        CHECK(copy()==Skin::Sealed);
        if (sync==27) publication.Revoke(&pose.s);
        else Pose_Session::Invalidate();
        CHECK(copy()==Skin::Unpaid);
        publication.Invalidate();
        CHECK(copy()==Skin::Inactive);
    }
    mesh_table.store(old_table);
}

// A bulk root and a sky root share the same static rig. The immediate
// sky result must neither wait for nor alias the first bulk instance.
void Static_Sky() {
    Scene scene;
    std::byte layer[128]{};
    Hierarchy_Stub bulk{nullptr,scene.layer},sky{nullptr,layer};
    bulk.Skeleton=&scene.a.s;
    sky.Skeleton=&scene.b.s;
    std::memcpy(bulk.Transform,scene.a.Rows(),sizeof bulk.Transform);
    std::memcpy(sky.Transform,scene.b.Rows(),sizeof sky.Transform);
    using Skin=poses::Publication::Skin;
    for (unsigned sync:{29u,30u}) {
        const bool verify=sync==30;
        sky.Flags[0]=0x20;
        {
            Tick tick(&scene.mode,scene.epoch,sync,sync-1,true);
            publication.Begin(sync,verify);
            publication.Capture_Model(tick.Root(bulk.Transform,scene.layer),bulk);
            CHECK(tick.Begin_Sky(layer,1,1));
            publication.Capture_Model(tick.Root(sky.Transform,layer),sky,true);
            CHECK(tick.Publish(&scene.mode,scene.epoch,sync,sync));
            publication.Publish();
            CHECK(publication.Sky_Count()==1 && publication.Checking()==verify);
        }
        Render render(&scene.mode,scene.epoch,sync);
        Evaluation eval(sky.Transform,layer);
        const auto* root=Evaluation::Select(sky.Transform);
        auto& b=scene.b;
        bool deferred=true;
        const auto lookup=[&] { return publication.Lookup(b.s,root,nullptr,0,&deferred); };
        const auto result=lookup();
        CHECK(result && !deferred && result.verify==verify && !result.visibility);
        CHECK(Same(result.world[2],31) && Same(result.palette[2],21));
        CHECK(!publication.Lookup(scene.a.s,root));
        const unsigned controls=_mm_getcsr();
        _mm_setcsr(controls^_MM_ROUND_DOWN);
        CHECK(!lookup() && !deferred);
        _mm_setcsr(controls);
        scene.rig.parents[2]=0;
        CHECK(!lookup());
        scene.rig.parents[2]=1;
        CHECK(lookup());
        if (verify) {
            b.world[1]=At(77);
            bool caught=false;
            try { result.Commit(b.s); }
            catch (const std::runtime_error&) { caught=true; }
            CHECK(caught);
            b.world[1]=At(24);
        }
        result.Commit(b.s);
        b.CheckPose(20);
        sky.Flags[0]=0;
        Bone_Matrix copy[3]{};
        CHECK(publication.Copy_Palette(sky,copy)==Skin::Ready && !std::memcmp(copy,b.palette,sizeof copy));
        scene.rig.inverse[2]=At(-11);
        CHECK(!lookup() && publication.Copy_Palette(sky,copy)==Skin::Changed);
        scene.rig.inverse[2]=At(-10);
        {
            Evaluation nested(bulk.Transform,scene.layer);
            const auto paid=Await(scene.a.s,Evaluation::Select(bulk.Transform));
            CHECK(paid.verify==verify && Same(paid.world[2],21));
            paid.Commit(scene.a.s);
            scene.a.CheckPose(10);
        }
        CHECK(lookup());
        publication.Revoke(&b.s);
        CHECK(publication.Copy_Palette(sky,copy)==Skin::Unpaid);
        publication.Invalidate();
        CHECK(!publication.Sky_Count() && !lookup() && publication.Copy_Palette(sky,copy)==Skin::Inactive);
    }
}
}

int main() {
    Scene scene;
    Adoption(scene);
    Revalidation(scene);
    Verification(scene);
    Lifetime(scene);
    Attachments(scene);
    Static_Sky();
    publication.Reset();
    Drain();
    CHECK(!writer && !rendering && !evaluation);
    std::puts("Verified static pose adoption, paid attachments, visibility, rig changes, lifetime, reentry and reset");
}
