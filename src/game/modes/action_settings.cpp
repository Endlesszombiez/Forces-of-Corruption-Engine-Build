#include "action_settings.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_wu/leaf_api_wu.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include "game/leaf/leaf_api.hpp"
#include <array>
#include <bit>
namespace {
using namespace engine::modes;
std::uint32_t ActionDefault=0;
void InitReduction(Reduction& r){r.Head=nullptr;r.Count=0;auto* h=static_cast<engine::modifiers::Node<float>*>(game_stl::Game_New(0x40));h->Left=h->Parent=h->Right=h;h->Color=h->Nil=1;r.Head=h;r.Lower=0;r.Upper=0;r.HasLower=r.HasUpper=0;}
void InitList(ActionList& list){list.Head=nullptr;list.Size=0;auto* head=static_cast<ActionNode*>(game_stl::Game_New(0x40));head->Next=head->Prev=head;list.Head=head;}
void InitNested(NestedTree& tree){tree.Head=nullptr;tree.Size=0;auto* head=static_cast<NestedNode*>(game_stl::Game_New(0x48));head->Left=head->Parent=head->Right=head;head->Color=head->Nil=1;tree.Head=head;}
void DestroyNested(void* self){auto& tree=*static_cast<NestedTree*>(self);leaf::Erase_Nested_Map_WH(self,self,tree.Head->Parent);game_stl::Game_Delete(tree.Head,0x48);}
struct Rollback {
    struct Entry{void(*Destroy)(void*);void* Object;};std::array<Entry,16> Entries;unsigned Count=0;bool Armed=true;
    void Add(void(*fn)(void*),void* object){Entries[Count++]={fn,object};}
    ~Rollback(){if(Armed)while(Count){const auto& e=Entries[--Count];e.Destroy(e.Object);}}
};
}
namespace engine::modes {std::uint32_t* Action_Default_Field() noexcept{return &ActionDefault;}}
void* leaf::Construct_Action_Settings_SY(void* self){
    auto& p=*static_cast<ActionSettings*>(self);Rollback rollback;
    leaf::Construct_Eleven_Tree_Settings_LA(&p.Base);rollback.Add(leaf::Destroy_Eleven_Trees_QQ,&p.Base);
    auto reduction=[&](Reduction& r){InitReduction(r);rollback.Add(engine::modifiers::Destroy_Modifier_Tree,&r);};
    auto list=[&](ValueList& v){InitList(v.List);v.Value=0;rollback.Add(leaf::Destroy_Key_List_LU,&v.List);};
    reduction(p.Tree160);for(auto& v:p.Lists180)list(v);reduction(p.Tree1f8);list(p.List218);
    InitList(p.List230.List);p.List230.Value=0;p.List230.Flags=0;rollback.Add(leaf::Destroy_Key_List_LU,&p.List230.List);
    list(p.List250);for(auto& r:p.Trees268)reduction(r);list(p.List2c8);InitNested(p.Tree2e0);rollback.Add(DestroyNested,&p.Tree2e0);p.Enabled=1;
    p.Tree1f8.Lower=std::bit_cast<float>(0xbf7d70a4u);p.Tree1f8.HasLower=1;for(auto& r:p.Trees268){r.Lower=std::bit_cast<float>(0xbf7d70a4u);r.HasLower=1;}
    engine::modifiers::ObjectKeyRecord initial;initial.ObjectId=0x3fffff;initial.Type=nullptr;initial.Key=UINT64_MAX;initial.Extra=0;
    const auto crc=leaf::crc32_bytes_Entry("",0,0);engine::modes::Append_Action(&p.List230.List,*engine::modes::Action_Default_Field(),0xffffffff,crc,&initial);
    rollback.Armed=false;return self;
}
REIMPL_REPLACE(0x140526890,leaf::Construct_Action_Settings_SY);
void leaf::Destroy_Container_Owner_WU(void* self){
    auto& p=*static_cast<ActionSettings*>(self);DestroyNested(&p.Tree2e0);
    leaf::Destroy_Key_List_LU(&p.List2c8.List);for(int i=2;i>=0;--i)engine::modifiers::Destroy_Modifier_Tree(&p.Trees268[i]);
    leaf::Destroy_Key_List_LU(&p.List250.List);leaf::Destroy_Key_List_LU(&p.List230.List);leaf::Destroy_Key_List_LU(&p.List218.List);
    engine::modifiers::Destroy_Modifier_Tree(&p.Tree1f8);for(int i=4;i>=0;--i)leaf::Destroy_Key_List_LU(&p.Lists180[i].List);
    engine::modifiers::Destroy_Modifier_Tree(&p.Tree160);leaf::Destroy_Eleven_Trees_QQ(&p.Base);
}
REIMPL_REPLACE(0x140526d00,leaf::Destroy_Container_Owner_WU);
