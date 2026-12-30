#include "game/anim/pose_batch.hpp"
#include <array>
#include <cassert>
#include <cstdio>
#include <cstring>
#include <limits>
#include <memory>
#include <random>
#include <thread>
#include <vector>
#include <xmmintrin.h>

namespace {
struct Matrix { float Row[3][4]; };
using Batch=engine::animation::Pose_Batch<Matrix>;
static_assert(sizeof(Matrix)==48);
static_assert(Batch::model_limit==4096 && Batch::bone_limit==65536);
static_assert(Batch::rig_limit==1024 && Batch::rig_bones==32768);
constexpr Matrix identity{{{1,0,0,0},{0,1,0,0},{0,0,1,0}}};

// Independent reference with the grouping used by Evaluate_Static_Skeleton.
Matrix Compose(const Matrix& parent,const Matrix& local) {
    Matrix out;
    for (unsigned r=0;r<3;++r) {
        const auto& p=parent.Row[r];
        for (unsigned c=0;c<4;++c) {
            const float xy=p[0]*local.Row[0][c]+p[1]*local.Row[1][c];
            const float z=p[2]*local.Row[2][c];
            out.Row[r][c]=xy+(c==3 ? z+p[3] : z);
        }
    }
    return out;
}

void Unavailable(const Batch& batch,unsigned index) {
    assert(!batch.World(index) && !batch.Palette(index));
}

void Equivalence(Batch& batch) {
    batch.Clear();
    constexpr unsigned n=97,models=113;
    std::mt19937 random(738);
    std::uniform_real_distribution<float> sample(-1.25f,1.25f);
    auto matrix=[&] {
        Matrix m;
        for (auto& row:m.Row)
            for (auto& value:row) value=random()%5 ? sample(random) : -0.f;
        return m;
    };
    std::array<std::uint16_t,n> parents{};
    std::array<Matrix,n> local{},inverse{};
    for (unsigned i=1;i<n;++i) {
        parents[i]=std::uint16_t(i<=12 ? i-1 : random()%i);
        local[i]=matrix();
        inverse[i]=matrix();
    }
    inverse[n-1].Row[1][2]=0.f; // Matches must distinguish +0 and -0.
    const auto rig=batch.Add_Rig(n,parents.data(),local.data(),inverse.data());
    assert(rig==0 && batch.rigs==1);
    const auto matches=[&] { return batch.Matches(rig,n,parents.data(),local.data(),inverse.data()); };
    // Root transform and palette slot zero are not authored rig inputs.
    parents[0]=0xffff;
    local[0]=matrix();
    inverse[0]=matrix();
    assert(matches());
    parents[2]=0;
    assert(!matches());
    parents[2]=1;
    const auto saved=local[1];
    local[1]=identity;
    assert(!matches());
    local[1]=saved;
    inverse[n-1].Row[1][2]=-inverse[n-1].Row[1][2];
    assert(!matches());
    inverse[n-1].Row[1][2]=-inverse[n-1].Row[1][2];
    assert(matches() && !batch.Matches(rig,n-1,parents.data(),local.data(),inverse.data()));

    std::vector<Matrix> world(n*models),palette(n*models);
    for (unsigned j=0;j<models;++j) {
        auto root=matrix();
        const auto index=batch.Add(rig,root.Row[0]);
        assert(index==j);
        Unavailable(batch,index);
        auto* rows=world.data()+j*n;
        rows[0]=root;
        for (unsigned i=1;i<n;++i) {
            rows[i]=Compose(rows[parents[i]],local[i]);
            palette[j*n+i]=Compose(rows[i],inverse[i]);
        }
        root={};
    }
    assert(batch.bones==n*models && batch.count==models);
    // Delay preparation until every caller-owned array has been overwritten.
    parents.fill(0xffff);
    local.fill({});
    inverse.fill({});
    std::thread worker([&] { batch.Prepare(); });
    worker.join();
    for (unsigned j=0;j<models;++j) {
        const auto* w=batch.World(j);
        const auto* p=batch.Palette(j);
        assert(w && p);
        assert(!std::memcmp(w,world.data()+j*n,n*sizeof(Matrix)));
        assert(!std::memcmp(p+1,palette.data()+j*n+1,(n-1)*sizeof(Matrix)));
    }
    Unavailable(batch,models);
    Unavailable(batch,Batch::model_limit);
    batch.Clear();
    assert(!batch.count && !batch.rigs && !batch.bones);
    Unavailable(batch,0);
    Unavailable(batch,models-1);
    assert(!batch.Matches(rig,n,parents.data(),local.data(),inverse.data()));
}

void Rejection(Batch& batch) {
    batch.Clear();
    std::uint16_t parents[3]={0xffff,0,1};
    Matrix rows[3]={identity,identity,identity};
    assert(batch.Add_Rig(0,parents,rows,rows)==Batch::rig_limit);
    assert(batch.Add_Rig(3,nullptr,rows,rows)==Batch::rig_limit);
    assert(batch.Add_Rig(3,parents,nullptr,rows)==Batch::rig_limit);
    assert(batch.Add_Rig(3,parents,rows,nullptr)==Batch::rig_limit);
    for (unsigned bad:{1u,2u,65535u}) {
        parents[1]=std::uint16_t(bad);
        assert(batch.Add_Rig(3,parents,rows,rows)==Batch::rig_limit);
    }
    parents[1]=0;
    assert(!batch.rigs && batch.Add(0,identity.Row[0])==Batch::model_limit);
    const auto good=batch.Add_Rig(3,parents,rows,rows);
    assert(good==0 && batch.Add(good,nullptr)==Batch::model_limit);
    assert(batch.Add(Batch::rig_limit,identity.Row[0])==Batch::model_limit);
    assert(!batch.count && !batch.bones);
    Matrix root=identity;
    root.Row[2][3]=std::numeric_limits<float>::infinity();
    const auto invalid_root=batch.Add(good,root.Row[0]);
    rows[2].Row[1][1]=std::numeric_limits<float>::quiet_NaN();
    Matrix clean[3]={identity,identity,identity};
    const auto invalid_local=batch.Add_Rig(3,parents,rows,clean);
    const auto invalid_bind=batch.Add_Rig(3,parents,clean,rows);
    const auto bad_world=batch.Add(invalid_local,identity.Row[0]);
    const auto bad_palette=batch.Add(invalid_bind,identity.Row[0]);
    rows[2]=identity;
    rows[1].Row[0][0]=std::numeric_limits<float>::max();
    root=identity;
    root.Row[0][0]=2.f;
    const auto large=batch.Add_Rig(3,parents,rows,clean);
    const auto overflow=batch.Add(large,root.Row[0]);
    const auto valid=batch.Add(good,identity.Row[0]);
    assert(batch.count==5 && valid==4);
    batch.Prepare();
    for (auto i:{invalid_root,bad_world,bad_palette,overflow}) Unavailable(batch,i);
    assert(batch.World(valid) && batch.Palette(valid));
    assert(!std::memcmp(batch.Palette(valid)+2,&identity,sizeof identity));
}

void Limits(Batch& batch) {
    batch.Clear();
    std::vector<std::uint16_t> parents(Batch::rig_bones+1);
    std::vector<Matrix> rows(Batch::rig_bones+1,identity);
    auto add=[&](unsigned n) { return batch.Add_Rig(n,parents.data(),rows.data(),rows.data()); };
    assert(add(Batch::rig_bones+1)==Batch::rig_limit);
    const auto full=add(Batch::rig_bones);
    assert(full==0 && add(1)==Batch::rig_limit);
    const auto first=batch.Add(full,identity.Row[0]);
    const auto second=batch.Add(full,identity.Row[0]);
    assert(first==0 && second==1 && batch.bones==Batch::bone_limit);
    assert(batch.Add(full,identity.Row[0])==Batch::model_limit);
    assert(batch.count==2 && batch.rigs==1);
    batch.Prepare();
    for (auto i:{first,second}) {
        assert(batch.World(i) && batch.Palette(i));
        assert(!std::memcmp(batch.World(i)+Batch::rig_bones-1,&identity,sizeof identity));
        assert(!std::memcmp(batch.Palette(i)+Batch::rig_bones-1,&identity,sizeof identity));
    }
    batch.Clear();
    for (unsigned i=0;i<Batch::rig_limit;++i) {
        const auto rig=add(1);
        assert(rig==i);
    }
    assert(add(1)==Batch::rig_limit);
    for (unsigned i=0;i<Batch::model_limit;++i) {
        const auto model=batch.Add(i%Batch::rig_limit,identity.Row[0]);
        assert(model==i);
    }
    assert(batch.Add(0,identity.Row[0])==Batch::model_limit);
    assert(batch.rigs==Batch::rig_limit && batch.count==Batch::model_limit && batch.bones==batch.count);
    Unavailable(batch,0);
    batch.Prepare();
    assert(batch.World(Batch::model_limit-1));
    assert(!std::memcmp(batch.World(Batch::model_limit-1),&identity,sizeof identity));
}

void Controls(Batch& batch) {
    const auto original=_mm_getcsr();
    const auto baseline=(original|_MM_MASK_MASK)&~(_MM_EXCEPT_MASK|_MM_ROUND_MASK);
    for (unsigned rounding:{_MM_ROUND_UP,_MM_ROUND_DOWN}) {
        _mm_setcsr(baseline|rounding);
        batch.Clear();
        _mm_setcsr(original);
        std::uint16_t parents[2]{};
        Matrix local[2]={identity,identity};
        Matrix inverse[2]={identity,identity};
        Matrix root=identity;
        // The sum lies halfway between two consecutive binary32 values.
        root.Row[0][3]=1.f;
        local[1].Row[0][3]=0x1p-24f;
        auto rig=batch.Add_Rig(2,parents,local,inverse);
        auto index=batch.Add(rig,root.Row[0]);
        std::thread worker([&] {
            const auto saved=_mm_getcsr();
            const auto different=baseline|_MM_EXCEPT_INVALID|
                (rounding==_MM_ROUND_UP ? _MM_ROUND_DOWN : _MM_ROUND_UP);
            _mm_setcsr(different);
            batch.Prepare();
            assert(_mm_getcsr()==different);
            _mm_setcsr(saved);
        });
        worker.join();
        assert(_mm_getcsr()==original);
        const auto* world=batch.World(index);
        const auto* palette=batch.Palette(index);
        const float expected=rounding==_MM_ROUND_UP ? 0x1.000002p0f : 1.f;
        assert(world && palette && world[1].Row[0][3]==expected && palette[1].Row[0][3]==expected);
    }
}
}

int main() {
    auto batch=std::make_unique<Batch>();
    Equivalence(*batch);
    Rejection(*batch);
    Limits(*batch);
    Controls(*batch);
    std::puts("Verified owned pose inputs, world and palette rows, invalid rigs, capacity and worker MXCSR");
}
