#include "terrain_patch.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include <cmath>
#include <new>
#include <stdexcept>
namespace engine::graphics {
namespace {
void Release(IUnknown*& p)noexcept{if(p){p->Release();p=nullptr;}}
void Release(RefCountClass*& p)noexcept{if(p){p->Release();p=nullptr;}}
}
Terrain_Patch::Terrain_Patch(Terrain_Query_Data* terrain,void* owner)noexcept:
 Terrain(terrain),Owner(owner),Vertex_Count(0),Stride(0),Format(0),Reserved1C(0),Vertices(nullptr),Colors(nullptr),OriginX(0),OriginY(0),TileX(0),TileY(0),Base(nullptr),Water(nullptr),MinV(0),MinU(0),MaxV(1),MaxU(1),Geometry_Dirty(1),Layers_Dirty(1),Reserved62{},Reference98(nullptr),ReferenceA0(nullptr),Center{.5f,.5f,.5f},Extent{.5f,.5f,.5f},Dirty(0){}
Terrain_Patch::~Terrain_Patch(){Clear_Terrain_Patch(this);}
void* Construct_Terrain_Patch(void* p,void* terrain,void* owner){return new(p)Terrain_Patch(static_cast<Terrain_Query_Data*>(terrain),owner);}
void Destroy_Terrain_Layer_Pass(Terrain_Layer_Pass* p)noexcept{
 Release(p->Vertices);Release(p->Texture);foundation::Deallocate_Sized(p,sizeof(*p));
}
void* Initialize_Terrain_Water_Pass(void* p)noexcept{new(p)Terrain_Water_Pass{};return p;}
void Clear_Terrain_Water_Pass(void* p)noexcept{auto& water=*static_cast<Terrain_Water_Pass*>(p);Release(water.Vertices);Release(water.Indices);}
void Clear_Terrain_Patch(void* p)noexcept{
 auto& patch=*static_cast<Terrain_Patch*>(p);Release(patch.Vertices);Release(patch.Colors);
 for(auto* list:{&patch.Passes,&patch.DualPasses})for(int i=0;i<list->Count();++i)if((*list)[i]){Destroy_Terrain_Layer_Pass((*list)[i]);(*list)[i]=nullptr;}
 if(patch.Water){Clear_Terrain_Water_Pass(patch.Water);foundation::Deallocate_Sized(patch.Water,sizeof(*patch.Water));patch.Water=nullptr;}
 if(patch.Base){Destroy_Terrain_Layer_Pass(patch.Base);patch.Base=nullptr;}
 Release(patch.Reference98);Release(patch.ReferenceA0);patch.Heights.Clear();
 // A resource destructor can publish another held reference during release.
 // Preserve the original final A0/98 checks, clearing our owned fields as well.
 Release(patch.ReferenceA0);Release(patch.Reference98);patch.DualPasses.Clear();patch.Passes.Clear();
}
void Update_Terrain_Node_Height_Bounds(void* self_raw, void* node_raw) {
    auto* self = static_cast<Terrain_Patch*>(self_raw);
    auto* node = static_cast<Terrain_Query_Node*>(node_raw);
    if (node->Right != nullptr) Update_Terrain_Node_Height_Bounds(self, node->Right);
    if (node->Left != nullptr) Update_Terrain_Node_Height_Bounds(self, node->Left);
    constexpr float kHalf = 0.5f;  // 0x1408007c0
    if (node->X != -1) {
        const std::int32_t x = self->OriginX + node->X;
        const std::int32_t y = self->OriginY + node->Y;
        const float a = leaf::Heightmap_Height_Clamped_CB(self->Terrain, x, y);
        float high = a;
        float low = a;
        const float b = leaf::Heightmap_Height_Clamped_CB(self->Terrain, x + 1, y);
        if (!(high >= b)) {
            high = b;
        } else {
            low = b;
            if (!(high > b)) high = b;
        }
        const float c = leaf::Heightmap_Height_Clamped_CB(self->Terrain, x + 1, y + 1);
        if (low >= c) low = c;
        if (!(high > c)) high = c;
        const float d = leaf::Heightmap_Height_Clamped_CB(self->Terrain, x, y + 1);
        if (low >= d) low = d;
        if (!(high > d)) high = d;
        const float half_height = (high - low) * kHalf;
        const float center = (high + low) * kHalf;
        self->Heights.Vector[node->Height_Index].Center = center;
        self->Heights.Vector[node->Height_Index].HalfHeight = half_height;
        return;
    }
    float minimum = 1.0e18f;    // 0x140800804
    float maximum = -1.0e18f;   // 0x140800810
    if (node->Left != nullptr) {
        const Terrain_Height_Range& pair = self->Heights.Vector[node->Left->Height_Index];
        const float bottom = pair.Center - pair.HalfHeight;
        if (!(bottom > minimum)) minimum = bottom;
        const float top = pair.HalfHeight + pair.Center;
        if (top >= maximum) maximum = top;
    }
    Terrain_Height_Range* bounds = self->Heights.Vector;
    if (node->Right != nullptr) {
        const Terrain_Height_Range& pair = bounds[node->Right->Height_Index];
        const float bottom = pair.Center - pair.HalfHeight;
        const float top = pair.HalfHeight + pair.Center;
        minimum = bottom < minimum ? bottom : minimum;   // minss
        maximum = top > maximum ? top : maximum;         // maxss
    }
    const float center = (maximum + minimum) * kHalf;
    const float half_height = (maximum - minimum) * kHalf;
    bounds[node->Height_Index].Center = center;
    self->Heights.Vector[node->Height_Index].HalfHeight = half_height;
}

void Update_Terrain_Patch_Heights(void* p,const void* input){
 auto& patch=*static_cast<Terrain_Patch*>(p);const auto& tree=*static_cast<const Terrain_Query_Tree*>(input);
 if(!tree.Root||!tree.Count||!patch.Terrain||patch.Terrain->Width<=0||patch.Terrain->Height<=0||!patch.Terrain->Cells||!std::isfinite(patch.Terrain->Height_Scale))throw std::invalid_argument("Invalid terrain patch height source");
 foundation::resize_trivial_vector(patch.Heights.Storage(),tree.Count,true,true);
 Update_Terrain_Node_Height_Bounds(&patch,tree.Root);
}
}
REIMPL_REPLACE(0x1401b57a0,engine::graphics::Construct_Terrain_Patch);
REIMPL_REPLACE(0x1401b5910,engine::graphics::Clear_Terrain_Patch);
REIMPL_REPLACE(0x1401bb1a0,engine::graphics::Initialize_Terrain_Water_Pass);
REIMPL_REPLACE(0x1401bb1d0,engine::graphics::Clear_Terrain_Water_Pass);
REIMPL_REPLACE(0x1401b7c30,engine::graphics::Update_Terrain_Node_Height_Bounds);
REIMPL_REPLACE(0x1401b7330,engine::graphics::Update_Terrain_Patch_Heights);
