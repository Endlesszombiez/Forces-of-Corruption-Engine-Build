#include "game/render/cull_layout.hpp"
#include "game/render/box_batch.hpp"
#include "ray_packets.hpp"
#include "cull_dispatch.hpp"
#include "game/foundation/allocator.hpp"
#include "game/foundation/array_storage.hpp"
#include <bit>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <limits>
#include <vector>
#include <unordered_set>
#include <xmmintrin.h>
namespace engine::graphics {
namespace {
using Node=Cull_Query_Node;using Entry=Cull_Query_Entry;using Entries=game_stl::Vector<Entry*>;
void Append(void* vector,void* value){foundation::Append_Qword(vector,reinterpret_cast<std::uintptr_t>(value));}
struct Temporary {Entries V{};~Temporary(){if(V.First)game_stl::Free_Storage(&V);}};
struct Registry {game_stl::Vector<Cull_Tree*> V{};~Registry(){if(V.First)game_stl::Free_Storage(&V);}};
Entry*& Head(void* object){return *reinterpret_cast<Entry**>(static_cast<std::byte*>(object)+8);}
void Unlink(Entry* entry){++Cull_Mutation;Cull_Dispatch::Unlink(entry);auto** link=&Head(entry->Object);while(*link&&*link!=entry)link=&(*link)->Object_Next;if(*link)*link=entry->Object_Next;}
Node* Allocate_Bank(){auto* p=static_cast<Node*>(foundation::Allocate(0xf0));std::memset(p,0,0xf0);Initialize_Cull_Node_Bank(p);return p;}
void Free_Bank(Node* p) noexcept{if(!p)return;for(unsigned i=0;i<3;++i){for(auto* child:{p[i].Left,p[i].Right})if(child&&!child->Embedded)Free_Bank(child);if(p[i].Entries.First)game_stl::Free_Storage(&p[i].Entries);}foundation::Deallocate(p);}
void Native_Report(const Node* node,const Entry*){const auto* b=node->Bounds;auto* f=Cull_Bounds_Log();if(!f)f=stderr;std::fprintf(f,"Bounds_Changed: %f(%8.8X), %f(%8.8X), %f(%8.8X), EXT: %f(%8.8X), %f(%8.8X), %f(%8.8X)\n%s\n",double(b[0]),std::bit_cast<unsigned>(b[0]),double(b[1]),std::bit_cast<unsigned>(b[1]),double(b[2]),std::bit_cast<unsigned>(b[2]),double(b[3]),std::bit_cast<unsigned>(b[3]),double(b[4]),std::bit_cast<unsigned>(b[4]),double(b[5]),std::bit_cast<unsigned>(b[5]),"Stack:\n");}
std::uint8_t Enabled(void* p){return static_cast<Cull_Tree*>(p)->Diagnostics;}
std::uint32_t Base_Enabled(void*){return 0;}
void Set_Entry_Node(Entry* e,Node* n){e->Node=n;}
}
std::FILE*& Cull_Bounds_Log() noexcept{static std::FILE* file=stderr;return file;}
Cull_Bounds_Reporter& Cull_Bounds_Reporter_Storage() noexcept{static Cull_Bounds_Reporter reporter=Native_Report;return reporter;}
game_stl::Vector<Cull_Tree*>& Cull_Tree_Registry() noexcept{static Registry registry;return registry.V;}
void Destroy_Cull_Tree_Registry(){auto& registry=Cull_Tree_Registry();if(registry.First)game_stl::Free_Storage(&registry);}
int Register_Cull_Tree_Registry_Exit(){return std::atexit(Destroy_Cull_Tree_Registry);}
Cull_Tree::Cull_Tree(){Construct_Cull_Tree(this);}Cull_Tree::~Cull_Tree() noexcept(false){Destroy_Cull_Tree(this);}
void* Initialize_Cull_Node_Bank(void* p){for(unsigned i=0;i<3;++i)std::memset(static_cast<std::byte*>(p)+i*0x50,0,74);return p;}
void* Delete_Cull_Node_Bank(void* p,std::uint32_t flags){auto* nodes=static_cast<Node*>(p);for(int i=2;i>=0;--i)if(nodes[i].Entries.First)game_stl::Free_Storage(&nodes[i].Entries);if(flags&1)foundation::Deallocate_Sized(p,0xf0);return p;}
void* Construct_Cull_Tree(void* p){if(rays::active)rays::active->field.Reset();auto& tree=*static_cast<Cull_Tree*>(p);tree.Table=Cull_Tree_Table();tree.Results=nullptr;auto* bank=Allocate_Bank();try{Append(&Cull_Tree_Registry(),p);}catch(...){Free_Bank(bank);throw;}tree.Root=bank;tree.Count=0;tree.Depth=0;tree.Dirty=0;tree.Relocations=0;tree.Threshold=500;tree.Time=0;tree.Diagnostics=0;return p;}
void Clear_Cull_Tree(void* p){if(rays::active)rays::active->field.Reset();auto& tree=*static_cast<Cull_Tree*>(p);tree.Results=nullptr;Flatten_Cull_Tree(tree.Root);for(auto** it=tree.Root->Entries.First;it!=tree.Root->Entries.Last;++it){Unlink(*it);foundation::Deallocate_Sized(*it,0x48);--Cull_Statistics().Entries;}tree.Root->Entries.Last=tree.Root->Entries.First;tree.Count=0;tree.Depth=0;}
void Destroy_Cull_Tree(void* p){auto& tree=*static_cast<Cull_Tree*>(p);tree.Table=Cull_Tree_Table();auto& registry=Cull_Tree_Registry();for(auto** it=registry.First;it!=registry.Last;++it)if(*it==p){std::memmove(it,it+1,std::size_t(registry.Last-it-1)*8);--registry.Last;break;}Clear_Cull_Tree(p);Delete_Cull_Node_Bank(tree.Root,1);tree.Table=Cull_System_Table();}
void* Delete_Cull_Tree(void* p,std::uint32_t flags){if(flags&2){auto* header=static_cast<std::uint64_t*>(p)-1;auto count=*header;auto* end=static_cast<Cull_Tree*>(p)+count;while(count--)Destroy_Cull_Tree(--end);if(flags&1)foundation::Deallocate_Sized(header,*header*0x38+8);return header;}Destroy_Cull_Tree(p);if(flags&1)foundation::Deallocate_Sized(p,0x38);return p;}
void* Delete_Cull_System(void* p,std::uint32_t flags){*static_cast<void***>(p)=Cull_System_Table();if(flags&1)foundation::Deallocate_Sized(p,0x10);return p;}
void** Cull_Tree_Table(){static void* table[]={reinterpret_cast<void*>(Delete_Cull_Tree),reinterpret_cast<void*>(Add_Cull_Object),reinterpret_cast<void*>(Remove_Cull_Object),reinterpret_cast<void*>(Enabled),reinterpret_cast<void*>(Relocate_Cull_Entry)};return table;}
void** Cull_System_Table(){static void* table[]={reinterpret_cast<void*>(Delete_Cull_System),reinterpret_cast<void*>(&_purecall),reinterpret_cast<void*>(&_purecall),reinterpret_cast<void*>(Base_Enabled),reinterpret_cast<void*>(&_purecall)};return table;}
std::uint32_t Classify_Cull_Box(const void* a,const void* b){auto* x=static_cast<const float*>(a);auto* y=static_cast<const float*>(b);float distance[3];for(unsigned i=0;i<3;++i)distance[i]=std::fabs(y[i]-x[i]);for(unsigned i=0;i<3;++i)if(distance[i]>x[i+3]+y[i+3])return 1;for(unsigned i=0;i<3;++i)if(!(x[i+3]-y[i+3]>distance[i]))return 8;return 2;}
void Union_Cull_Box(void* a,const void* b){auto* x=static_cast<float*>(a);auto* y=static_cast<const float*>(b);float lo[3],hi[3];for(unsigned i=0;i<3;++i){float aa=x[i]-x[i+3],bb=y[i]-y[i+3];lo[i]=aa<bb?aa:bb;aa=x[i+3]+x[i];bb=y[i+3]+y[i];hi[i]=aa>bb?aa:bb;}for(unsigned i=0;i<3;++i)x[i]=(hi[i]+lo[i])*.5f;for(unsigned i=0;i<3;++i)x[i+3]=std::fabs(hi[i]-lo[i])*.5f;}
void* Find_Cull_Node(void* p,const void* bounds){auto& n=*static_cast<Node*>(p);if(n.Left)if(auto* child=Find_Cull_Node(n.Left,bounds))return child;if(n.Right)if(auto* child=Find_Cull_Node(n.Right,bounds))return child;return Classify_Cull_Box(p,bounds)==2?p:nullptr;}
void Scale_Cull_Node_Bounds(void* p,float scale){++Cull_Mutation;auto& node=*static_cast<Node*>(p);node.Bounds[4]=scale*node.Bounds[4];node.Bounds[5]=scale*node.Bounds[5];node.Bounds[3]=scale*node.Bounds[3];if(node.Left)Scale_Cull_Node_Bounds(node.Left,scale);if(node.Right)Scale_Cull_Node_Bounds(node.Right,scale);}
void Insert_Cull_Node_Entry(void* p,void* e){
    if (rays::active) rays::active->Invalidate(p);
    ++Cull_Mutation;
 auto& node=*static_cast<Node*>(p);auto* entry=static_cast<Entry*>(e);
 float old_bounds[6];std::memcpy(old_bounds,node.Bounds,24);
 const auto old_index=entry->Index;auto* old_node=entry->Node;bool appended=false;
 try{
  Union_Cull_Box(node.Bounds,entry->Bounds);entry->Index=static_cast<unsigned>(node.Entries.size());
  Append(&node.Entries,entry);appended=true;entry->Node=p;
  if (rays::active) rays::active->field.Changed(entry->System,entry->Bounds);
  using Flag=std::uint8_t(*)(void*);
  if(reinterpret_cast<Flag>((*static_cast<void***>(entry->System))[3])(entry->System))Cull_Bounds_Reporter_Storage()(&node,entry);
 }catch(...){
  if (rays::active) rays::active->Invalidate(p);
  ++Cull_Mutation; // A diagnostic reporter may have reentered before throwing.
  if(appended)--node.Entries.Last;
  std::memcpy(node.Bounds,old_bounds,24);entry->Index=old_index;entry->Node=old_node;throw;
 }
}
void Remove_Cull_Node_Entry(void* p,void* e){if(rays::active)rays::active->Invalidate(p);++Cull_Mutation;auto& node=*static_cast<Node*>(p);auto* entry=static_cast<Entry*>(e);const auto count=static_cast<unsigned>(node.Entries.size());if(entry->Index<count&&node.Entries.First[entry->Index]==entry){auto* last=node.Entries.First[count-1];node.Entries.First[entry->Index]=last;last->Index=entry->Index;--node.Entries.Last;}entry->Node=nullptr;}
void Add_Cull_Object(void* p,void* object){auto& tree=*static_cast<Cull_Tree*>(p);auto* entry=static_cast<Entry*>(foundation::Allocate(0x48));entry->System=p;entry->Object=object;entry->Node=nullptr;entry->Index=0;entry->Object_Next=Head(object);Head(object)=entry;try{using Bounds=const float*(*)(void*);auto* box=reinterpret_cast<Bounds>((*static_cast<void***>(object))[1])(object);std::memcpy(entry->Bounds,box,24);auto* node=Find_Cull_Node(tree.Root,entry->Bounds);if(!node)node=tree.Root;Insert_Cull_Node_Entry(node,entry);if(static_cast<Node*>(node)->Entries.size()>16)tree.Dirty=1;}catch(...){if(entry->Node)Remove_Cull_Node_Entry(entry->Node,entry);Unlink(entry);foundation::Deallocate(entry);throw;}++Cull_Statistics().Entries;++tree.Count;}
void Remove_Cull_Object(void* p,void* object){auto& tree=*static_cast<Cull_Tree*>(p);auto* entry=Head(object);while(entry&&entry->System!=p)entry=entry->Object_Next;if(!entry)return;Remove_Cull_Node_Entry(entry->Node,entry);Unlink(entry);foundation::Deallocate_Sized(entry,0x48);--Cull_Statistics().Entries;--tree.Count;}
void Relocate_Cull_Entry(void* p,void* e,const void* box){
    ++Cull_Mutation;
 auto& tree=*static_cast<Cull_Tree*>(p);auto* entry=static_cast<Entry*>(e);auto* old_node=static_cast<Node*>(entry->Node);
 float old_bounds[6];std::memcpy(old_bounds,entry->Bounds,24);std::memcpy(entry->Bounds,box,24);
 if(!old_node||Classify_Cull_Box(old_node,box)==2){
  if (rays::active) rays::active->field.Changed(entry->System,entry->Bounds);
  if (rays::active && old_node) rays::active->Move(old_node,entry->Index,entry->Bounds);
  return;
 }
 const auto old_index=entry->Index;Remove_Cull_Node_Entry(old_node,entry);auto* node=old_node;
 while(node->Parent){node=node->Parent;if(Classify_Cull_Box(node,box)==2)break;}
 try{Insert_Cull_Node_Entry(node,entry);}catch(...){
  if (rays::active) rays::active->Invalidate(old_node);
  ++Cull_Mutation;
  // Removal retained capacity. Restore the swap-with-last without allocation.
  auto* displaced=old_node->Entries.First[old_index];
  const auto last=static_cast<unsigned>(old_node->Entries.size());
  *old_node->Entries.Last++=displaced;displaced->Index=last;
  old_node->Entries.First[old_index]=entry;entry->Index=old_index;entry->Node=old_node;
  std::memcpy(entry->Bounds,old_bounds,24);
  // An insertion reporter may have seeded the field while detached.
  if (rays::active) rays::active->field.Changed(entry->System,entry->Bounds);
  throw;
 }
 ++Cull_Statistics().Changes;++tree.Relocations;
 if(static_cast<std::int32_t>(tree.Relocations*5u)>static_cast<std::int32_t>(tree.Count))tree.Dirty=1;
}
void Flatten_Cull_Tree(void* p){if(rays::active)rays::active->Invalidate(p);++Cull_Mutation;auto& node=*static_cast<Node*>(p);for(auto** child:{&node.Left,&node.Right}){if(!*child)continue;Flatten_Cull_Tree(*child);for(unsigned i=0;i<(*child)->Entries.size();++i)Append(&node.Entries,(*child)->Entries.First[i]);(*child)->Entries.Last=(*child)->Entries.First;if(!(*child)->Embedded)Delete_Cull_Node_Bank(*child,1);*child=nullptr;}if(node.Parent||node.Entries.First==node.Entries.Last)return;std::memcpy(node.Bounds,node.Entries.First[0]->Bounds,24);for(auto** it=node.Entries.First;it!=node.Entries.Last;++it){Union_Cull_Box(node.Bounds,(*it)->Bounds);Set_Entry_Node(*it,&node);}}
void Partition_Cull_Entries(void* p,std::int32_t axis,void* left,void* right){if(rays::active)rays::active->Invalidate(p);++Cull_Mutation;auto& node=*static_cast<Node*>(p);Temporary moved;moved.V=node.Entries;node.Entries={};float minimum=std::numeric_limits<float>::max(),maximum=-std::numeric_limits<float>::max();const auto count=static_cast<unsigned>(moved.V.size());for(unsigned i=0;i<count;++i){auto* e=moved.V.First[i];float key=std::bit_cast<float>(e->Index);if(axis==-1)key=(e->Bounds[3]*e->Bounds[3]+e->Bounds[4]*e->Bounds[4])+e->Bounds[5]*e->Bounds[5];else if(axis>=0&&axis<=2)key=e->Bounds[axis];e->Index=std::bit_cast<unsigned>(key);minimum=minimum<key?minimum:key;maximum=maximum>key?maximum:key;}if(minimum>=maximum)maximum=minimum+1;const auto half=count>>1;if(count<16){auto key=[](Entry* e){return std::bit_cast<float>(e->Index);};for(unsigned i=1;i<count;++i){auto* saved=moved.V.First[i];unsigned j=i;while(j&&key(moved.V.First[j-1])>key(saved)){moved.V.First[j]=moved.V.First[j-1];--j;}moved.V.First[j]=saved;}for(unsigned i=0;i<count;++i)Append(i<half?left:right,moved.V.First[i]);}else{Temporary buckets[16];const float reciprocal=1.f/(maximum-minimum);for(unsigned i=0;i<count;++i){auto* e=moved.V.First[i];float scaled=((std::bit_cast<float>(e->Index)-minimum)*16.f)*reciprocal;int index=_mm_cvtt_ss2si(_mm_set_ss(scaled));if(index<0)index=0;else if(index>15)index=15;Append(&buckets[index].V,e);}unsigned index=0;for(auto& bucket:buckets)for(auto** it=bucket.V.First;it!=bucket.V.Last;++it,++index)Append(index<half?left:right,*it);}}
std::int32_t Split_Cull_Tree(void* p,void* bounds,std::int32_t depth){auto& node=*static_cast<Node*>(p);const auto* box=static_cast<Node*>(bounds);if(depth>16||node.Entries.size()<4)return 0;Temporary parts[2];int axis=box->Bounds[3]>box->Bounds[4]&&box->Bounds[3]>box->Bounds[5]?0:box->Bounds[4]>box->Bounds[5]?1:2;Partition_Cull_Entries(p,axis,&parts[0].V,&parts[1].V);int heights[2];for(unsigned k=0;k<2;++k){Node* child;if(!node.Embedded){child=&node+k+1;child->Embedded=static_cast<std::uint16_t>(k+1);}else child=Allocate_Bank();(k?node.Right:node.Left)=child;child->Parent=&node;for(unsigned i=0;i<parts[k].V.size();++i){auto* entry=parts[k].V.First[i];if(!i)std::memcpy(child->Bounds,entry->Bounds,24);Insert_Cull_Node_Entry(child,entry);}heights[k]=Split_Cull_Tree(child,&node,depth+1);}return (heights[0]>heights[1]?heights[0]:heights[1])+1;}
namespace {
struct Saved {Entry* Value;void* Node;std::uint32_t Index;};
using Saved_List=std::vector<Saved,foundation::Allocator<Saved>>;
void Save(Node* p,Saved_List& values){for(auto** it=p->Entries.First;it!=p->Entries.Last;++it)values.push_back({*it,(*it)->Node,(*it)->Index});if(p->Left)Save(p->Left,values);if(p->Right)Save(p->Right,values);}
void Rebase(Node* node,Node* from,Node* to){auto fix=[&](Node* p){for(unsigned i=0;i<3;++i)if(p==from+i)return to+i;return p;};node->Parent=fix(node->Parent);node->Left=fix(node->Left);node->Right=fix(node->Right);for(auto** it=node->Entries.First;it!=node->Entries.Last;++it)(*it)->Node=node;if(node->Left)Rebase(node->Left,from,to);if(node->Right)Rebase(node->Right,from,to);}
}
namespace {
void Publish_Bank(Cull_Tree& tree, Node* working) noexcept {
    if (rays::active) rays::active->Clear();
    ++Cull_Mutation;
    auto* stable = tree.Root;
    for (unsigned i = 0; i < 3; ++i) {
        for (auto* child : {stable[i].Left, stable[i].Right})
            if (child && !child->Embedded) Free_Bank(child);
        if (stable[i].Entries.First) game_stl::Free_Storage(&stable[i].Entries);
    }
    std::memcpy(stable, working, 3 * sizeof(Node));
    Rebase(stable, working, stable);
    foundation::Deallocate(working);
}
}

bool Restore_Cull_Layouts(const std::vector<Cull_Layout>& layouts) {
    using Bank = std::unique_ptr<Node, decltype(&Free_Bank)>;
    std::vector<Bank> banks;
    banks.reserve(layouts.size());
    auto release = [](Entry* e) { foundation::Deallocate(e); };
    std::vector<std::unique_ptr<Entry, decltype(release)>> pending;
    std::unordered_set<void*> transferred;
    for (const auto& layout : layouts) {
        if (!layout.Tree || !layout.Tree->Root ||
            layout.Entries.size() != layout.Tree->Count + layout.Transfers.size()) return false;
        // Stage detached entries. Inserting through Add_Cull_Object here
        // would mutate the live tree even if another owner failed later.
        std::size_t transfer = 0;
        auto resolve = [&](std::size_t index) -> Entry* {
            if (auto* entry = layout.Entries[index])
                return entry->System == layout.Tree ? entry : nullptr;
            if (transfer == layout.Transfers.size()) return nullptr;
            const auto& row = layout.Transfers[transfer++];
            if (!row.Object || row.Index != index || !transferred.insert(row.Object).second) return nullptr;
            for (auto* e = Head(row.Object); e; e = e->Object_Next)
                if (e->System == layout.Tree) return nullptr;
            // Same live bounds slot used by Add_Cull_Object.
            using Bounds = const float*(*)(void*);
            auto* box = reinterpret_cast<Bounds>((*static_cast<void***>(row.Object))[1])(row.Object);
            if (!box || std::memcmp(box, row.Bounds, sizeof row.Bounds)) return nullptr;
            std::unique_ptr<Entry, decltype(release)> e(
                static_cast<Entry*>(foundation::Allocate(sizeof(Entry))), release);
            *e = {};
            e->System = layout.Tree;
            e->Object = row.Object;
            std::memcpy(e->Bounds, box, sizeof e->Bounds);
            pending.push_back(std::move(e));
            return pending.back().get();
        };
        Bank root(Allocate_Bank(), Free_Bank);
        std::size_t next = 0, first = 0;
        auto build = [&](auto& visit, Node* node, unsigned depth) -> bool {
            if (next >= layout.Nodes.size() || depth > 17) return false;
            const auto& record = layout.Nodes[next++];
            if (record.Size > layout.Entries.size() - first || record.Children > 1) return false;
            std::memcpy(node->Bounds, record.Bounds, sizeof node->Bounds);
            // Insert_Cull_Node_Entry would expand the box and publish the
            // new node/index prematurely. Stage only the pointer vector.
            for (unsigned i = 0; i < record.Size; ++i) {
                auto* entry = resolve(first++);
                if (!entry) return false;
                Append(&node->Entries,entry);
            }
            if (record.Children) {
                for (unsigned side = 0; side < 2; ++side) {
                    auto*& child = side ? node->Right : node->Left;
                    if (node->Embedded) child = Allocate_Bank();
                    else {
                        child = node + side + 1;
                        child->Embedded = static_cast<std::uint16_t>(side + 1);
                    }
                    child->Parent = node;
                    if (!visit(visit, child, depth + 1)) return false;
                }
            }
            return true;
        };
        if (!build(build, root.get(), 0) || next != layout.Nodes.size() ||
            first != layout.Entries.size() || transfer != layout.Transfers.size())
            return false;
        banks.push_back(std::move(root));
    }

    // No allocation or failure paths from here. Rebase preserves the stable
    // root addresses. Only the staged transfers acquire new object links.
    std::size_t transfer = 0;
    for (std::size_t i = 0; i < layouts.size(); ++i) {
        const auto& layout = layouts[i];
        auto& tree = *layout.Tree;
        Publish_Bank(tree, banks[i].release());
        std::size_t first = 0;
        for (const auto& node : layout.Nodes)
            for (unsigned j = 0; j < node.Size; ++j) {
                auto* entry = layout.Entries[first++];
                if (!entry) {
                    entry = pending[transfer++].release();
                    entry->Object_Next = Head(entry->Object);
                    Head(entry->Object) = entry;
                    ++tree.Count;
                    ++Cull_Statistics().Entries;
                }
                entry->Index = j;
            }
        tree.Results = nullptr;
        tree.Depth = static_cast<std::int32_t>(layout.Depth);
        tree.Dirty = static_cast<std::uint8_t>(layout.Dirty);
        tree.Relocations = layout.Relocations;
        tree.Time = layout.Time;
    }
    return true;
}
namespace {
// The registered splitter exposes intermediate nodes and indices to diagnostic
// callbacks. Only batch the ordinary tree whose slot 3 just reads Diagnostics.
bool Can_Batch(const Cull_Tree& tree, const Entries& entries) {
    if (tree.Diagnostics || tree.Table != Cull_Tree_Table() ||
        Cull_Tree_Table()[3] != reinterpret_cast<void*>(Enabled)) return false;
    for (auto** it = entries.First; it != entries.Last; ++it)
        if ((*it)->System != &tree) return false;
    return true;
}

// Partition_Cull_Entries uses a stable insertion sort below 16 entries.
// Otherwise concatenate 16 stable buckets, even if a bucket straddles the
// halfway point. Preserve the two float multiplies and truncation separately.
void Order_Range(Entry* const* input, Entry** output, unsigned count, unsigned axis) {
    if (count < 16) {
        for (unsigned i = 0; i < count; ++i) {
            auto* entry = input[i];
            unsigned j = i;
            while (j && output[j-1]->Bounds[axis] > entry->Bounds[axis]) {
                output[j] = output[j-1];
                --j;
            }
            output[j] = entry;
        }
        return;
    }

    float minimum = std::numeric_limits<float>::max();
    float maximum = -minimum;
    for (unsigned i = 0; i < count; ++i) {
        const float key = input[i]->Bounds[axis];
        minimum = minimum < key ? minimum : key;
        maximum = maximum > key ? maximum : key;
    }
    if (minimum >= maximum) maximum = minimum + 1;
    const float reciprocal = 1.f / (maximum - minimum);
    unsigned cursor[16]{};
    for (unsigned i = 0; i < count; ++i) {
        auto* entry = input[i];
        const float scaled = ((entry->Bounds[axis] - minimum) * 16.f) * reciprocal;
        const int index = _mm_cvtt_ss2si(_mm_set_ss(scaled));
        // Index is scratch during a split. Rebuild restores it on failure.
        entry->Index = index < 0 ? 0 : index > 15 ? 15 : index;
        ++cursor[entry->Index];
    }
    unsigned offset = 0;
    for (auto& position : cursor) {
        const auto size = position;
        position = offset;
        offset += size;
    }
    for (unsigned i = 0; i < count; ++i) {
        auto* entry = input[i];
        output[cursor[entry->Index]++] = entry;
    }
}

// Input and scratch are disjoint slices of the two root lists. Exchange
// their roles on descent. Only leaves need to own persistent entry arrays.
// Publish_Bank sets the final back-links, including those in embedded nodes.
int Split_Range(Node& node, const Node& bounds, Entry** input, Entry** scratch,
                unsigned count, int depth) {
    if (depth > 16 || count < 4) {
        foundation::Reallocate_Qwords(&node.Entries, count);
        for (unsigned i = 0; i < count; ++i) {
            input[i]->Index = i;
            *node.Entries.Last++ = input[i];
        }
        return 0;
    }
    // Deliberately use the parent's extents, including its tie rule.
    const float* box = bounds.Bounds;
    const unsigned axis = box[3] > box[4] && box[3] > box[5] ? 0 : box[4] > box[5] ? 1 : 2;
    Order_Range(input, scratch, count, axis);
    const unsigned half = count >> 1;
    int heights[2];
    for (unsigned side = 0; side < 2; ++side) {
        auto*& child = side ? node.Right : node.Left;
        if (node.Embedded) child = Allocate_Bank();
        else {
            child = &node + side + 1;
            child->Embedded = static_cast<std::uint16_t>(side + 1);
        }
        child->Parent = &node;
        const unsigned start = side ? half : 0;
        const unsigned size = side ? count - half : half;
        // Match Insert_Cull_Node_Entry, including the first self-union.
        std::memcpy(child->Bounds, scratch[start]->Bounds, sizeof child->Bounds);
        for (unsigned i = 0; i < size; ++i)
            Union_Cull_Box(child->Bounds, scratch[start+i]->Bounds);
        heights[side] = Split_Range(*child, node, scratch + start, input + start, size, depth + 1);
    }
    return 1 + (heights[0] > heights[1] ? heights[0] : heights[1]);
}
}

void Rebuild_Cull_Tree(void* p) {
    auto& tree = *static_cast<Cull_Tree*>(p);
    Saved_List saved;
    saved.reserve(tree.Count);
    Save(tree.Root, saved);
    Node* working = Allocate_Bank();
    try {
        if (saved.empty()) std::memcpy(working->Bounds, tree.Root->Bounds, sizeof working->Bounds);
        else foundation::Reallocate_Qwords(&working->Entries, saved.size());
        for (const auto& entry : saved) *working->Entries.Last++ = entry.Value;
        Flatten_Cull_Tree(working);

        Temporary small, large;
        if (!saved.empty()) foundation::Reallocate_Qwords(&small.V, saved.size());
        for (auto** it = working->Entries.First; it != working->Entries.Last; ++it) {
            auto* e = *it;
            const float yz = e->Bounds[4] > e->Bounds[5] ? e->Bounds[4] : e->Bounds[5];
            const float extent = e->Bounds[3] > yz ? e->Bounds[3] : yz;
            if (extent > tree.Threshold) Append(&large.V, e);
            else *small.V.Last++ = e;
        }

        auto depth = tree.Depth;
        if (small.V.size() >= 4 && Can_Batch(tree, small.V)) {
            Temporary scratch;
            scratch.V = working->Entries;
            working->Entries = {};
            depth = Split_Range(*working, *working, small.V.First, scratch.V.First,
                                static_cast<unsigned>(small.V.size()), 0);
        } else {
            working->Entries.Last = working->Entries.First;
            for (unsigned i = 0; i < small.V.size(); ++i) {
                small.V.First[i]->Index = i;
                *working->Entries.Last++ = small.V.First[i];
            }
            if (small.V.size()) depth = Split_Cull_Tree(working, working, 0);
        }
        for (auto** it = large.V.First; it != large.V.Last; ++it) {
            (*it)->Index = static_cast<unsigned>(working->Entries.size());
            Append(&working->Entries, *it);
        }
        Scale_Cull_Node_Bounds(working, 1.1f);
        Publish_Bank(tree, working);
        tree.Depth = depth;
        tree.Relocations = 0;
        tree.Dirty = 0;
        ++Cull_Statistics().Rebuilds;
    } catch (...) {
        for (const auto& entry : saved) {
            entry.Value->Node = entry.Node;
            entry.Value->Index = entry.Index;
        }
        Free_Bank(working);
        throw;
    }
}
void Refresh_Cull_Trees(float now){auto& registry=Cull_Tree_Registry();auto** end=registry.Last;for(auto** it=registry.First;it!=end;++it){auto* tree=*it;if(tree->Dirty&&(now-tree->Time)>1.f){tree->Time=now;Rebuild_Cull_Tree(tree);if(Cull_Statistics().Maximum_Depth<=tree->Depth)Cull_Statistics().Maximum_Depth=tree->Depth;end=registry.Last;}}}
}
#include "core/hook.hpp"
REIMPL_REPLACE(0x14020e370,engine::graphics::Construct_Cull_Tree);
REIMPL_REPLACE(0x14020e440,engine::graphics::Destroy_Cull_Tree);
REIMPL_REPLACE(0x14029b720,engine::graphics::Delete_Cull_Tree);
REIMPL_REPLACE(0x1402116a0,engine::graphics::Delete_Cull_System);
REIMPL_REPLACE(0x1402115c0,engine::graphics::Initialize_Cull_Node_Bank);
REIMPL_REPLACE(0x1402116d0,engine::graphics::Delete_Cull_Node_Bank);
REIMPL_REPLACE(0x14020e550,engine::graphics::Clear_Cull_Tree);
REIMPL_REPLACE(0x14020e600,engine::graphics::Add_Cull_Object);
REIMPL_REPLACE(0x14020e6d0,engine::graphics::Remove_Cull_Object);
REIMPL_REPLACE(0x14020f0a0,engine::graphics::Relocate_Cull_Entry);
REIMPL_REPLACE(0x14020fbe0,engine::graphics::Remove_Cull_Node_Entry);
REIMPL_REPLACE(0x14020f960,engine::graphics::Insert_Cull_Node_Entry);
REIMPL_REPLACE(0x14020f600,engine::graphics::Flatten_Cull_Tree);
REIMPL_REPLACE(0x140210480,engine::graphics::Find_Cull_Node);
REIMPL_REPLACE(0x140210d30,engine::graphics::Scale_Cull_Node_Bounds);
REIMPL_REPLACE(0x14020bb60,engine::graphics::Classify_Cull_Box);
REIMPL_REPLACE(0x140211790,engine::graphics::Union_Cull_Box);
REIMPL_REPLACE(0x140210610,engine::graphics::Partition_Cull_Entries);
REIMPL_REPLACE(0x14020fc50,engine::graphics::Split_Cull_Tree);
REIMPL_REPLACE(0x14020f180,engine::graphics::Rebuild_Cull_Tree);
REIMPL_REPLACE(0x14020f000,engine::graphics::Refresh_Cull_Trees);
REIMPL_REPLACE(0x1407ed2c0,engine::graphics::Destroy_Cull_Tree_Registry);
REIMPL_REPLACE(0x140014bf0,engine::graphics::Register_Cull_Tree_Registry_Exit);
REIMPL_REPLACE(0x1402118f0,engine::graphics::Enabled);
