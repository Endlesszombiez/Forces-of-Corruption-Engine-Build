#pragma once
#include "game/chunk/chunk_types.hpp"
#include "game/visibility/grid.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>

namespace engine::saves {
// Slot 73 recreates player grids and clears the cell lists on visibility
// behaviors. Restore the counts and the lists that will remove them together.
// Leave the terrain mask, behavior ownership and simulation clocks alone.
class Space_Visibility {
    using Word = std::uint32_t;
    using Byte = std::uint8_t;
    using Grid = visibility::Grid;
    using Cell_List = visibility::Indices;
    // Version 2 appends the squared movement threshold to each fixed
    // footprint header. Keep the original prefix readable for v1 saves.
    static constexpr Word Version = 2;
    static constexpr Word Limit = 64u << 20;
    struct Header { Word Version, Frame, Players, Grids, Sources; };
    struct Layer {
        Word Player;
        int Columns, Rows;
        float Width, Height, Top, Left, Bottom, Right;
        int Stamp;
        Word Flag;
    };
    struct Footprint {
        Word Actor, Owner;
        float X, Y;
        Word Force, Updated, Count;
    };
    static_assert(sizeof(Header)==20 && sizeof(Layer)==44 && sizeof(Footprint)==28);

public:
    static constexpr Word Tag = 0x47535646; // FVSG
    struct Behavior {
        Byte Base[0x40];
        float X,Y,Threshold;
        Byte Pad[4];
        Cell_List Cells;
        Byte Force,Updated;
    };
    struct Source { Word Actor, Owner; Behavior* State; };
    struct View {
        Word Frame, Players;
        Grid* const* Grids;
        std::vector<Source> Sources;
    };

private:
    std::vector<Byte> bytes;
    bool seen = false;
    static Word Checksum(const Byte* data, std::size_t length) {
        Word value = 2166136261u;
        for (std::size_t i=0;i<length;++i) value = (value ^ data[i]) * 16777619u;
        return value;
    }
    bool Append(const void* data, std::size_t size) {
        if (size > Limit - bytes.size()) return false;
        if (size) {
            const auto* start = static_cast<const Byte*>(data);
            bytes.insert(bytes.end(),start,start+size);
        }
        return true;
    }
    template<class T> bool Take(std::size_t& pos,T& item) const {
        if (pos > bytes.size() || sizeof item > bytes.size()-pos) return false;
        std::memcpy(&item,bytes.data()+pos,sizeof item);
        pos += sizeof item;
        return true;
    }
    static bool Describe(const View& view,Header& h,Word& cells) {
        if (!view.Grids || !view.Players || view.Players>101 || view.Sources.size()>65536) return false;
        h = {Version,view.Frame,view.Players,0,static_cast<Word>(view.Sources.size())};
        cells = 0;
        for (Word i=0;i<view.Players;++i) {
            const auto* g = view.Grids[i];
            if (!g) continue;
            if (g->Columns<1 || g->Columns>512 || g->Rows<1 || g->Rows>512 ||
                g->Count!=g->Columns*g->Rows || !g->Codes || !g->Uses || !g->Gaps ||
                (cells && g->Count!=static_cast<int>(cells)) ||
                !(g->CellWidth>0) || !(g->CellHeight>0) || !std::isfinite(g->CellWidth) ||
                !std::isfinite(g->CellHeight) ||
                !std::isfinite(g->Top) || !std::isfinite(g->Left) ||
                !std::isfinite(g->Bottom) || !std::isfinite(g->Right) || !(g->Top>g->Bottom && g->Right>g->Left)) return false;
            cells = static_cast<Word>(g->Count);
            ++h.Grids;
        }
        Word previous=0;
        for (const auto& s:view.Sources) {
            if (!s.State || s.Actor>=0x3fffff || (previous && s.Actor<previous)) return false;
            previous=s.Actor+1;
        }
        return cells!=0;
    }
    static Layer Describe_Layer(Word player,const Grid& g) {
        return {player,g.Columns,g.Rows,g.CellWidth,g.CellHeight,g.Top,g.Left,g.Bottom,g.Right,g.Timestamp,g.Flag50};
    }
    static bool Valid(const Footprint& f,Word cells) {
        return f.Count<=cells && f.Force<=1 && f.Updated<=1 && std::isfinite(f.X) && std::isfinite(f.Y);
    }
    // Mark by actor so overlapping footprints remain legal across sources.
    static bool Valid_Cells(const Footprint& f,const Word* indices,std::vector<Word>& marks) {
        for (Word j=0;j<f.Count;++j) {
            const auto cell=indices[j];
            if (cell>=marks.size() || marks[cell]==f.Actor+1) return false;
            marks[cell]=f.Actor+1;
        }
        return true;
    }
    struct Pending {
        Cell_List Value{};
        Footprint Saved{};
        float Threshold{};
        ~Pending() { if (Value.First) game_stl::Free_Storage(&Value); }
        Pending() = default;
        Pending(const Pending&) = delete;
        Pending& operator=(const Pending&) = delete;
    };

public:
    bool Capture(const View& view) {
        bytes.clear();
        Header header;
        Word cells;
        if (!Describe(view,header,cells) || !Append(&header,sizeof header)) return false;
        for (Word i=0;i<view.Players;++i) {
            const auto* g=view.Grids[i];
            if (!g) continue;
            auto p=Describe_Layer(i,*g);
            if (p.Flag>1 || !Append(&p,sizeof p) || !Append(g->Codes,cells) ||
                !Append(g->Gaps,cells) || !Append(g->Uses,cells*2)) return false;
        }
        std::vector<Word> marks(cells);
        for (const auto& s:view.Sources) {
            const auto& b=*s.State;
            if (b.Cells.size()>cells) return false;
            Footprint f{s.Actor,s.Owner,b.X,b.Y,b.Force,b.Updated,static_cast<Word>(b.Cells.size())};
            if (!Valid(f,cells) || !Valid_Cells(f,b.Cells.First,marks) ||
                !std::isfinite(b.Threshold) || b.Threshold<0) return false;
            if (!Append(&f,sizeof f) || !Append(&b.Threshold,sizeof b.Threshold) ||
                !Append(b.Cells.First,f.Count*4)) return false;
        }
        Word sum=Checksum(bytes.data(),bytes.size());
        return Append(&sum,sizeof sum);
    }

    template<class Writer> bool Write(Writer& writer) const {
        if (bytes.empty() || !writer.Begin_Chunk(Tag)) return false;
        const bool wrote=writer.Write(bytes.data(),static_cast<int>(bytes.size()),nullptr);
        return writer.End_Chunk() && wrote;
    }

    template<class Reader> bool Read(Reader& reader) {
        const auto size=reader.Cur_Chunk_Length();
        if (seen || size<sizeof(Header)+sizeof(Word) || size>Limit ||
            (reader.Headers[reader.Depth-1].Size & kChunkHasSubchunks)) {
            seen=true;
            bytes.clear();
            return true;
        }
        seen=true;
        bytes.resize(size);
        if (reader.Read(bytes.data(),static_cast<int>(size),nullptr)) return true;
        bytes.clear();
        return false;
    }

    bool Present() const { return seen; }
    void Trace(const char* phase,Word frame) const {
        std::fprintf(stderr,"Fork ion visibility: phase=%s frame=%u bytes=%zu checksum=%u\n",
                     phase,frame,bytes.size(),Checksum(bytes.data(),bytes.size()));
    }

    bool Restore(const View& view) const {
        Header expected,actual;
        Word cells,sum;
        std::size_t pos=0;
        if (!Describe(view,expected,cells) || !Take(pos,actual) ||
            (actual.Version!=1 && actual.Version!=Version)) return false;
        expected.Version=actual.Version;
        if (std::memcmp(&expected,&actual,sizeof actual) || bytes.size()<pos+sizeof sum) return false;
        const auto end=bytes.size()-sizeof sum;
        std::memcpy(&sum,bytes.data()+end,sizeof sum);
        if (Checksum(bytes.data(),end)!=sum) return false;
        struct Change { Grid* Destination; Layer Meta; const Byte* Data; };
        std::vector<Change> layers;
        for (Word i=0;i<view.Players;++i) {
            auto* g=view.Grids[i];
            if (!g) continue;
            Layer p;
            auto shape=Describe_Layer(i,*g);
            if (!Take(pos,p) || std::memcmp(&p,&shape,offsetof(Layer,Stamp)) ||
                p.Flag>1 || pos>end || cells*4>end-pos) return false;
            layers.push_back({g,p,bytes.data()+pos});
            pos+=cells*4;
        }
        std::vector<Word> marks(cells);
        std::vector<Pending> pending(actual.Sources);
        for (Word i=0;i<actual.Sources;++i) {
            auto& f=pending[i].Saved;
            const auto& s=view.Sources[i];
            if (!Take(pos,f) || f.Actor!=s.Actor || f.Owner!=s.Owner || !Valid(f,cells)) return false;
            auto& threshold=pending[i].Threshold;
            if (actual.Version==2 && (!Take(pos,threshold) || !std::isfinite(threshold) || threshold<0))
                return false;
            if (pos>end || f.Count*4>end-pos) return false;
            if (!f.Count) continue;
            auto* values=static_cast<Word*>(game_stl::Allocate_Bytes(f.Count*4));
            pending[i].Value={values,values+f.Count,values+f.Count};
            std::memcpy(values,bytes.data()+pos,f.Count*4);
            if (!Valid_Cells(f,values,marks)) return false;
            pos+=f.Count*4;
        }
        if (pos!=end) return false;
        // No further allocations or callbacks. Pending releases the old lists.
        for (const auto& layer:layers) {
            auto& g=*layer.Destination;
            g.Timestamp=layer.Meta.Stamp;
            g.Flag50=static_cast<Byte>(layer.Meta.Flag);
            std::memcpy(g.Codes,layer.Data,cells);
            std::memcpy(g.Gaps,layer.Data+cells,cells);
            std::memcpy(g.Uses,layer.Data+2*cells,cells*2);
        }
        for (Word i=0;i<actual.Sources;++i) {
            auto& b=*view.Sources[i].State;
            const auto& f=pending[i].Saved;
            b.X=f.X; b.Y=f.Y;
            if (actual.Version==2) b.Threshold=pending[i].Threshold;
            b.Force=static_cast<Byte>(f.Force);
            b.Updated=static_cast<Byte>(f.Updated);
            std::swap(b.Cells,pending[i].Value);
        }
        return true;
    }
};

// Scope staging to a single Load_Save_Game_ACV, across registry loading,
// reference fixups, then world-grid setup. Ignore unrelated or nested modes.
struct Visibility_Load {
    inline static thread_local Visibility_Load* Current=nullptr;
    Visibility_Load* Previous=Current;
    Space_Visibility Snapshot;
    const void* Mode=nullptr;
    Visibility_Load() { Current=this; }
    ~Visibility_Load() { Current=Previous; }
    Visibility_Load(const Visibility_Load&)=delete;
    Visibility_Load& operator=(const Visibility_Load&)=delete;
};
bool View_Space_Visibility(void* mode,Space_Visibility::View& view);
}
