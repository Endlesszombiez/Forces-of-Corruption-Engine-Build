#include "game/render/motion_check.hpp"
#include <cassert>
#include <cstdio>
#include <memory>
using namespace engine::graphics;

int main() {
    auto h=std::make_unique<motion_check::History>();
    lasers::View view{};
    view.perspective=true;
    view.near_z=1;
    view.far_z=10;
    view.inverse[0]=view.inverse[5]=view.inverse[10]=1;
    view.projection[0]=view.projection[5]=1;
    view.projection[14]=-1;
    motion_check::Point point{1,1,1,{0,0,-2}};
    auto sample=[&](unsigned i,bool commit=true) {
        h->Begin(i);
        h->Draw(point,view);
        h->Draw(point,view);
        auto result=h->Compare(1280,720,[](int x,int y){ return x>=636 && x<640 && y==360; });
        if (commit) h->Commit();
        return result;
    };
    assert(sample(1).tracked==1);
    view.inverse[3]=.01f;
    assert(!sample(2).moved);
    point.xyz[0]=-.01f;
    assert(sample(3).nearby==1);
    point.xyz[0]=0;
    ++point.epoch;
    assert(!sample(4).moved);
    point.xyz[0]=-.01f;
    ++point.view;
    assert(!sample(5).moved);
    point.xyz[0]=0;
    assert(sample(6,false).nearby==1);
    assert(!sample(7).moved);
    point.id+=8192;
    point.xyz[0]=-.01f;
    assert(!sample(8).moved);
    point.xyz[2]=1;
    assert(!sample(9).tracked);
    point.xyz[2]=-2;
    point.xyz[0]=.9f;
    assert(!sample(10).nearby);
    point.xyz[0]=0;
    assert(!sample(1).moved);
    point.xyz[0]=-.01f;
    h->Begin(2);
    h->Draw(point,view,42);
    h->Receipts_Only();
    auto pixels=[](int,int) { return true; };
    assert(!h->Compare(1280,720,pixels).at);
    h->Draw(point,view);
    auto other=point;
    other.xyz[0]+=.001f;
    h->Draw(other,view,50);
    assert(!h->Compare(1280,720,pixels).at);
    h->Draw(point,view,60);
    auto proof=h->Compare(1280,720,pixels);
    assert(proof.nearby==1 && proof.witness==point.id && proof.at==60);
    assert(!h->Compare(1280,720,[](int,int){return false;}).at);
    std::puts("Camera compensation, pixel support, generation, failed frame and wrap passed");
}
