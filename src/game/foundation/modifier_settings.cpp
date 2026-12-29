#include "modifier_reduction.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
namespace engine::modifiers {
void Set_Default_Bounds(Reduction<float>& tree, std::size_t index) noexcept {
    if (index == 0) {
        tree.Upper = 0.75f;
        tree.HasUpper = 1;
    } else if (index <= 6 || index == 9 || index == 10) {
        tree.Lower = (index == 1 || index == 3 || index == 4) ? -1.0f : -0.99f;
        tree.HasLower = 1;
    }
}
void Destroy_Modifier_Values(void* self){
    auto* values=static_cast<game_stl::Vector<Modifier<float>>*>(self);
    if(!values->First)return;
    auto* last=values->Last;
    for(auto* p=values->First;p!=last;++p)leaf::Clear_Object_Key_Record(reinterpret_cast<std::uint8_t*>(p)+0x10);
    game_stl::Free_Storage(values);
}
void Erase_Modifier_Tree(void* tree,void* allocator,void* node){
    auto* n=static_cast<Node<float>*>(node);
    while(!n->Nil){Erase_Modifier_Tree(tree,allocator,n->Right);auto* left=n->Left;Destroy_Modifier_Values(&n->First);game_stl::Game_Delete(n,0x40);n=left;}
}
}
REIMPL_REPLACE(0x140084de0,engine::modifiers::Erase_Modifier_Tree);
REIMPL_REPLACE(0x140084f90,engine::modifiers::Destroy_Modifier_Values);
namespace {
void DestroyTree(engine::modifiers::Reduction<float>& tree){
    auto* head=tree.Head;engine::modifiers::Erase_Modifier_Tree(&tree,&tree,head->Parent);
    head->Parent=head;head->Left=head;head->Right=head;tree.Count=0;tree.Lower=0;tree.Upper=0;tree.HasLower=0;tree.HasUpper=0;
    // Original repeated erase on the now-empty sentinel has no work.
    game_stl::Game_Delete(tree.Head,0x40);
}
}
namespace leaf {
void* Construct_Eleven_Tree_Settings_LA(void* self) {
    auto* settings = static_cast<engine::modifiers::Settings*>(self);
    std::size_t built=0;
    try {
    for (auto& tree : settings->Trees) {
        tree.Head = nullptr; tree.Count = 0;
        auto* head = static_cast<engine::modifiers::Node<float>*>(game_stl::Game_New(0x40));
        head->Left = head; head->Parent = head; head->Right = head; head->Color = 1; head->Nil = 1;
        tree.Head = head; tree.Lower = 0; tree.Upper = 0; tree.HasLower = 0; tree.HasUpper = 0; ++built;
    }
    } catch(...) {while(built)DestroyTree(settings->Trees[--built]);throw;}
    for (std::size_t i = 0; i < 11; ++i)
        engine::modifiers::Set_Default_Bounds(settings->Trees[i], i);
    return self;
}
REIMPL_REPLACE(0x140535cb0, leaf::Construct_Eleven_Tree_Settings_LA);

void Destroy_Eleven_Trees_QQ(void* self){auto* s=static_cast<engine::modifiers::Settings*>(self);for(int i=10;i>=0;--i)DestroyTree(s->Trees[i]);}
REIMPL_REPLACE(0x140535fb0,leaf::Destroy_Eleven_Trees_QQ);
}
namespace engine::modifiers {
void Destroy_Modifier_Tree(void* tree){DestroyTree(*static_cast<Reduction<float>*>(tree));}
Float_Reduction_Owner::Float_Reduction_Owner(){
 auto* head=static_cast<Node<float>*>(game_stl::Game_New(0x40));
 head->Left=head->Parent=head->Right=head;head->Color=1;head->Nil=1;Value.Head=head;
}
Float_Reduction_Owner::~Float_Reduction_Owner(){Destroy_Modifier_Tree(&Value);}
SettingsOwner::SettingsOwner(){leaf::Construct_Eleven_Tree_Settings_LA(&Value);}
SettingsOwner::~SettingsOwner(){leaf::Destroy_Eleven_Trees_QQ(&Value);}
}

namespace {
struct Default_Modifier_Owner;
Default_Modifier_Owner*& Bound_Default_Modifier() noexcept {
 static Default_Modifier_Owner* bound=nullptr;
 return bound;
}
struct Default_Modifier_Owner {
 alignas(8) std::uint8_t Value[0x30]{};
 bool Live=false;
 Default_Modifier_Owner() {
  leaf::Construct_Node_Holder_Entry(Value);
  Live=true;
  Bound_Default_Modifier()=this;
 }
 void Release() noexcept {
  if(Live){leaf::Reset_Map_Pair_JL(Value);Live=false;}
 }
 ~Default_Modifier_Owner(){Release();Bound_Default_Modifier()=nullptr;}
};
}
namespace engine::modifiers {
const void* Default_Modifier_State(){
 static Default_Modifier_Owner owner;
 return owner.Value;
}
void Destroy_Default_Modifier_State() noexcept {
 // Called only after users have quiesced, as for the original atexit callback.
 if(auto* owner=Bound_Default_Modifier())owner->Release();
}
}
