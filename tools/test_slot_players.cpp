// Exercise nested player validation without loading a game or publishing
// any native objects. Optional arguments are read-only native slot paths.
#include "game/saves/slot_layout.hpp"
#include <cassert>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <vector>

using Bytes=std::vector<unsigned char>;
using namespace engine::saves::slot_layout;
struct Reader {
    struct Frame { unsigned id,begin,end; };
    const Bytes& data;
    unsigned pos;
    std::vector<Frame> frames;
    unsigned records=0;
    unsigned Get_Position() const { return pos; }
    unsigned Cur_Chunk_Id() const { return frames.back().id; }
    unsigned Cur_Chunk_Length() const { return frames.back().end-frames.back().begin; }
    unsigned Cur_Micro_Chunk_Id() const { return Cur_Chunk_Id(); }
    unsigned Cur_Micro_Chunk_Length() const { return Cur_Chunk_Length(); }
    bool open(unsigned width) {
        const auto end=frames.empty() ? data.size() : frames.back().end;
        if(end-pos<2*width)return false;
        unsigned id=0,len=0;
        std::memcpy(&id,&data[pos],width);
        std::memcpy(&len,&data[pos+width],width);
        len&=0x7fffffff;
        if(len>end-pos-2*width)return false;
        pos+=2*width;
        frames.push_back({id,pos,pos+len});
        if(width==4 && frames.size()==2 && id==1)++records;
        return true;
    }
    bool Open_Chunk(){return open(4);}
    bool Open_Micro_Chunk(){return open(1);}
    bool Close_Chunk(){pos=frames.back().end;frames.pop_back();return true;}
    bool Close_Micro_Chunk(){return Close_Chunk();}
};
bool valid(const Bytes& b) {
    Reader reader{b,0};
    return reader.Open_Chunk() && Players(reader) && reader.Close_Chunk() && reader.pos==b.size();
}
Bytes chunk(unsigned id,const Bytes& content) {
    Bytes b(8);
    const auto n=static_cast<unsigned>(content.size());
    std::memcpy(b.data(),&id,4);
    std::memcpy(b.data()+4,&n,4);
    b.insert(b.end(),content.begin(),content.end());
    return b;
}
Bytes operator+(Bytes a,const Bytes& b) {
    a.insert(a.end(),b.begin(),b.end());
    return a;
}
int main(int argc,char** argv) {
    const auto record=chunk(0,{10,8,1,2,3,4,5,6,7,8,20,4,1,2,3,4,99,0});
    const auto player=chunk(1,record+chunk(0x13,{9,4,0,1,2,3})+chunk(88,{1,2}));
    assert(valid(chunk(1002,player+player)));
    const auto ai=chunk(0,{1,8,1,2,3,4,5,6,7,8,2,4,1,2,3,4,99,0})+chunk(1,{1,2});
    assert(valid(chunk(1002,player+chunk(1,record+chunk(1,ai)))));
    for (const auto& bad:{chunk(0,{1,4,1,2,3,4}),chunk(0,{2,2,1,2}),
                          chunk(0,{1,8,1,2}),chunk(0,{1}),ai+Bytes{2,2}}) {
        assert(!valid(chunk(1002,player+chunk(1,record+chunk(1,bad)))));
    }
    assert(!valid(chunk(1002,{})));
    assert(!valid(chunk(1002,player+chunk(1,{}))));
    for (const auto& bad:{chunk(0,{10,4,1,2,3,4}),chunk(0,{20,2,1,2}),
                          chunk(0,{20,4,1,2}),chunk(0x13,{10,0}),chunk(0x13,{1,1,2}),
                          chunk(0x16,{0x40,0}),chunk(0xf,{0x2b,4,0,1,2,3}),
                          chunk(0x22,{0x23,0}),chunk(0x10,{1}),Bytes{1,2,3}}) {
        assert(!valid(chunk(1002,player+chunk(1,record+bad))));
    }
    for(int i=1;i<argc;++i) {
        std::ifstream file(argv[i],std::ios::binary);
        assert(file);
        const Bytes b(std::istreambuf_iterator<char>(file),{});
        assert(b.size()>24);
        unsigned start=0;
        if(!std::memcmp(b.data(),"RGMH",4)) {
            std::memcpy(&start,b.data()+20,4);
            start+=0x2028;
        }
        assert(start<b.size());
        Reader reader{b,start};
        bool seen=false;
        while(reader.Open_Chunk()) {
            if(reader.Cur_Chunk_Id()==1002) {
                assert(!seen && Players(reader));
                seen=true;
            }
            assert(reader.Close_Chunk());
        }
        assert(seen && reader.pos==b.size());
        std::printf("Slot %d passed with %u players\n",i,reader.records);
    }
    std::puts("Player record, field shapes, extensions and malformed tails passed");
}
