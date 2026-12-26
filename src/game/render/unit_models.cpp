#include "unit_models.hpp"
#include "asset_paths.hpp"
#include "mesh_support.hpp"
#include "game/io/content.hpp"
#include "game/model/vertex_types.hpp"
#include "game/profile/enhancements.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <span>

namespace model { void upgrade_legacy_vertex(void*, const void*) noexcept; }
namespace engine::graphics::units {
namespace {
namespace fs = std::filesystem;
using Bytes = std::span<const unsigned char>;
constexpr size_t MaxFile = 256u << 20;
struct Invalid {};
void Check(bool condition) { if (!condition) throw Invalid{}; }

bool Safe_Name(std::string_view name) {
    return !name.empty() && name.size() <= 200 && name.back() != ' ' && name.back() != '.' &&
        name.find_first_of("<>:\"/\\|?*") == name.npos && name.find('\0') == name.npos;
}
fs::path Root() {
    wchar_t file[32768];
    const auto n = GetModuleFileNameW(nullptr, file, std::size(file));
    Check(n && n < std::size(file));
    return fs::path(file).parent_path() / L"HD3D";
}
bool Plain_Directory(const fs::path& path) {
    const auto flags = GetFileAttributesW(path.c_str());
    return flags != INVALID_FILE_ATTRIBUTES && (flags & FILE_ATTRIBUTE_DIRECTORY) &&
           !(flags & FILE_ATTRIBUTE_REPARSE_POINT);
}
template<class T = unsigned>
T Value(Bytes bytes, size_t offset = 0) {
    Check(offset <= bytes.size() && sizeof(T) <= bytes.size() - offset);
    T value;
    std::memcpy(&value, bytes.data()+offset, sizeof value);
    return value;
}
std::string Text(Bytes bytes) {
    Check(!bytes.empty() && bytes.size() <= 1024 && !bytes.back());
    return {reinterpret_cast<const char*>(bytes.data()),bytes.size()-1};
}
template<class F>
void Chunks(Bytes bytes, F visit, bool micro = false) {
    while (!bytes.empty()) {
        const unsigned header = micro ? 2 : 8;
        Check(bytes.size() >= header);
        const auto id = micro ? bytes[0] : Value(bytes);
        const auto length = micro ? bytes[1] : Value(bytes,4) & 0x7fffffff;
        Check(length <= bytes.size()-header);
        visit(id,bytes.subspan(header,length));
        bytes = bytes.subspan(header+length);
    }
}

using Matrix = std::array<float,12>;
Matrix Compose(const Matrix& a, const Matrix& b) {
    Matrix out{};
    for (int i=0; i<12; ++i) {
        const int row = (i/4)*4, col = i%4;
        for (int j=0; j<3; ++j) out[i] += a[row+j]*b[j*4+col];
        if (col==3) out[i] += a[i];
        Check(std::isfinite(out[i]));
    }
    return out;
}
struct Bone { Matrix Bind; bool Enabled; };
void Skeleton(Bytes data, std::vector<Bone>& bones) {
    unsigned count = 0;
    Chunks(data,[&](unsigned id, Bytes b) {
        if (id==0x201) count=Value(b);
        if (id!=0x202) return;
        const auto index=bones.size();
        Chunks(b,[&](unsigned kind, Bytes bone) {
            if (kind<0x204 || kind>0x206) return;
            Check(bone.size()==52+4*(kind-0x204));
            const auto parent=Value(bone);
            auto local=Value<Matrix>(bone,bone.size()-48);
            Check(!index || parent<index);
            const bool enabled=kind==0x204 || Value(bone,4)!=0;
            bones.push_back({index ? Compose(bones[parent].Bind,local) : local,enabled});
        });
        Check(bones.size()==index+1);
    });
    Check(count==bones.size());
}

void Geometry(Part& part, Bytes data, bool& wide) {
    unsigned count=0, triangles=0, encoding=0;
    Bytes vertices, order;
    std::string format;
    Chunks(data,[&](unsigned id, Bytes b) {
        switch (id) {
        case 0x10001: Check(!count && b.size()==128); count=Value(b); triangles=Value(b,4); break;
        case 0x10002: format=Text(b); break;
        case 0x10003: case 0x10005: case 0x10007:
            Check(!encoding); encoding=id; vertices=b; break;
        case 0x10004: Check(order.empty()); order=b; break;
        case 0x10006:
            Check(b.size()%4==0 && b.size()<=32768*4);
            for (size_t i=0; i<b.size(); i+=4) part.Bones.push_back(Value(b,i));
            break;
        }
    });
    Check(count && triangles && encoding && !format.empty());
    const size_t n = size_t(triangles)*3;
    const bool large = order.size()==n*4;
    Check(large || order.size()==n*2);
    wide |= large;
    part.Indices.resize(n);
    for (size_t i=0; i<n; ++i) {
        const auto v = large ? Value(order,i*4) : Value<uint16_t>(order,i*2);
        Check(v<count);
        part.Indices[i]=v;
    }
    const int type=model::Find_Vertex_Type(format.c_str());
    auto* descriptor=model::Get_Vertex_Type(type);
    Check(descriptor!=nullptr);
    const size_t stride=encoding==0x10007 ? 144 : encoding==0x10005 ? 128 : descriptor->Methods->Size(descriptor);
    Check(stride && vertices.size()==count*stride && count<=MaxFile/144);
    part.Vertices.resize(count);
    for (unsigned i=0; i<count; ++i) {
        const auto* source=vertices.data()+i*stride;
        auto& vertex=part.Vertices[i];
        if (encoding==0x10007) std::memcpy(vertex.data(),source,144);
        else if (encoding==0x10005) model::upgrade_legacy_vertex(vertex.data(),source);
        else model::Unpack_Vertex(type,vertex.data(),source);
        for (int j=0; j<8; ++j) Check(std::isfinite(vertex[j]) && std::abs(vertex[j])<1e10f);
    }
}
bool Helper(std::string_view name) {
    return name.find("shadow")!=name.npos || name.starts_with("shield") ||
        name.starts_with("collision") || name.starts_with("engines_") ||
        name.find("_alt")!=name.npos ||
        (name.find("_lod")!=name.npos && name.find("_lod0")==name.npos);
}

// Use the same binding order for previews and live renderables. Partial packs
// can target individual named surfaces. A single unnamed replacement uses
// the first visible body surface, skipping shadow volumes and engine markers.
void Match(Model& parts, const std::vector<std::string_view>& slots) {
    std::vector<bool> taken(slots.size());
    for (size_t i=0; i<parts.size(); ++i) {
        auto& part=parts[i];
        size_t index=0;
        while (index<slots.size() && (taken[index] || _stricmp(part.Name.c_str(),slots[index].data()))) ++index;
        if (index==slots.size() && parts.size()==slots.size()) index=i;
        if (index==slots.size() && parts.size()==1) {
            index=0;
            while (index<slots.size() && Helper(Asset_Basename(slots[index].data()))) ++index;
        }
        Check(index<slots.size() && !taken[index]);
        taken[index]=true;
        part.Target=index;
    }
}
Model Decode(Bytes data, bool hd) {
    Model result;
    std::vector<Bone> bones;
    bool wide=false;
    unsigned slot=0;
    Chunks(data,[&](unsigned id, Bytes b) {
        if (id==0x200) Skeleton(b,bones);
        if (id==0x400) {
            std::string name, texture, effect;
            bool hidden=false;
            unsigned expected=0;
            const size_t begin=result.size();
            Chunks(b,[&](unsigned kind, Bytes c) {
                if (kind==0x401) name=Text(c);
                if (kind==0x402) {
                    Check(c.size()==128);
                    expected=Value(c);
                    // Same flag as model_loading.cpp. The next word marks
                    // queryable geometry, including visible hardpoints.
                    hidden=Value(c,32)==1;
                }
                if (kind==0x10100) {
                    texture.clear();
                    effect.clear();
                    Chunks(c,[&](unsigned field, Bytes param) {
                        if (field==0x10101) effect=Asset_Basename(Text(param).c_str());
                        if (field!=0x10105) return;
                        std::string key;
                        Chunks(param,[&](unsigned x, Bytes v) {
                            if (x==1) key=Text(v);
                            if (x==2 && (_stricmp(key.c_str(),"BaseTexture")==0 ||
                                         _stricmp(key.c_str(),"DiffuseTexture")==0)) texture=Asset_Basename(Text(v).c_str());
                        },true);
                    });
                }
                if (kind!=0x10000) return;
                Part& part=result.emplace_back();
                part.Name=name;
                part.Slot=slot;
                part.Texture=Safe_Name(texture) ? texture : "";
                part.Hidden=hidden || effect.ends_with("shadowvolume") || effect=="meshcollision" ||
                    effect=="meshshield" || Parse_Mesh_Alternate(name.c_str())>0;
                if (effect=="meshalpha" || effect=="rskinalpha") part.Blend=Preview_Blend::Alpha;
                if (effect=="meshadditive" || effect=="rskinadditive") part.Blend=Preview_Blend::Additive;
                Geometry(part,c,wide);
            });
            Check(!name.empty() && result.size()-begin==expected);
            ++slot;
        }
        if (id==0x1300) ++slot; // lights also occupy hierarchy slots
        if (id==0x600) Chunks(b,[&](unsigned kind, Bytes link) {
            if (kind!=0x602) return;
            unsigned index=UINT_MAX, bone=UINT_MAX;
            Chunks(link,[&](unsigned field, Bytes v) {
                if (field==2) index=Value(v);
                if (field==3) bone=Value(v);
            },true);
            Check(index<slot && bone<bones.size());
            for (auto& part:result) if (part.Slot==index && part.Bones.empty()) {
                part.Transform=bones[bone].Bind;
                part.Hidden |= !bones[bone].Enabled;
            }
        });
    });
    Check(!result.empty() && (!hd || wide));
    return result;
}
}

std::vector<std::string> Catalog() {
    std::vector<std::string> names;
    auto* manager=The_Archive_Manager();
    if (!manager) return names;
    WIN32_FIND_DATAA data{};
    auto* handle=engine_io::Find_First(*manager,"Data\\Art\\Models\\*.alo",&data);
    if (handle==INVALID_HANDLE_VALUE) return names;
    struct Close { void* Manager; void* Handle; ~Close(){engine_io::Close_Search(Manager,Handle);} } close{manager,handle};
    do {
        auto name=Asset_Basename(data.cFileName);
        if (!(data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && Safe_Name(name)) names.push_back(name);
    } while (engine_io::Find_Next(manager,handle,&data));
    std::sort(names.begin(),names.end());
    names.erase(std::unique(names.begin(),names.end()),names.end());
    return names;
}
bool Prepare_Folders() noexcept {
    if (!enhancements::Enabled(enhancements::Feature::HD_Art)) return true;
    try {
        const auto root=Root();
        fs::create_directory(root);
        Check(Plain_Directory(root));
        auto names=Catalog();
        if (std::binary_search(names.begin(),names.end(),"ev_tartancruiser")) names.emplace_back("Tartan_cruiser");
        unsigned errors=0;
        for (const auto& name:names) {
            std::error_code error;
            const auto folder=root/name;
            try {
                if (!Plain_Directory(folder) && !fs::create_directory(folder,error)) ++errors;
            } catch (const fs::filesystem_error&) { ++errors; }
        }
        std::fprintf(stderr,"HD3D folders: %zu models, %u unavailable\n",names.size(),errors);
        return !errors && !names.empty();
    } catch (...) {
        std::fputs("HD3D folder unavailable. Using original models.\n",stderr);
        return false;
    }
}
Model Read_Stock(const std::string& name) {
    Check(Safe_Name(name));
    FileClass stream(("Data\\Art\\Models\\"+name+".alo").c_str());
    Check(stream.Open(FILE_ACCESS_READ,false));
    const auto size=stream.Size();
    Check(size && size<=MaxFile);
    std::vector<unsigned char> data(size);
    Check(stream.Read(data.data(),size)==static_cast<int>(size));
    stream.Close();
    auto parts=Decode(data,false);
    // Full detail uses the highest numbered LOD. Keep every slot for
    // matching HD replacements, including meshes that the viewer skips.
    int detail=0;
    for (const auto& part:parts) if (!part.Hidden)
        detail=std::max(detail,Parse_Mesh_LOD(part.Name.c_str()));
    for (auto& part:parts) {
        const auto lod=Parse_Mesh_LOD(part.Name.c_str());
        if (lod>=0 && lod!=detail) part.Hidden=true;
    }
    return parts;
}
Model Read_HD(const std::string& name, const std::vector<std::string_view>& slots) {
    if (!enhancements::Enabled(enhancements::Feature::HD_Art) || !Safe_Name(name)) return {};
    const auto root=Root();
    if (!Plain_Directory(root)) return {};
    std::vector<fs::path> folders{root/name};
    if (name=="ev_tartancruiser") folders.emplace_back(root/"Tartan_cruiser");
    for (const auto& folder:folders) {
        if (!Plain_Directory(folder)) continue;
        std::vector<fs::path> files;
        std::error_code error;
        for (const auto& item:fs::directory_iterator(folder,error)) {
            const auto& path=item.path();
            if (_wcsicmp(path.extension().c_str(),L".alo")==0 &&
                !(GetFileAttributesW(path.c_str()) & (FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT)))
                files.push_back(path);
        }
        std::sort(files.begin(),files.end());
        for (const auto& path:files) {
            try {
                const auto size=fs::file_size(path);
                Check(size && size<=MaxFile);
                std::ifstream file(path,std::ios::binary);
                std::vector<unsigned char> data(size);
                Check(bool(file.read(reinterpret_cast<char*>(data.data()),size)));
                auto model=Decode(data,true);
                Match(model,slots);
                return model;
            } catch (...) {
                std::fprintf(stderr,"HD3D rejected candidate for %s\n",name.c_str());
            }
        }
    }
    return {};
}
}
