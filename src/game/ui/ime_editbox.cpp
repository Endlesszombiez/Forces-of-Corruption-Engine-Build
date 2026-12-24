#include "ime_editbox.hpp"
#include "render_pointer_vectors.hpp"
#include "ui_scenes.hpp"
#include "game/input/ime_dispatch.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/render/draw_queue.hpp"
#include "game/leaf/leaf_acw/leaf_api_acw.hpp"
#include "game/leaf/leaf_acy/leaf_api_acy.hpp"
#include "game/leaf/leaf_acg/leaf_api_acg.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_nq/leaf_api_nq.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <array>
#include <memory>
#include <stdexcept>
namespace engine::ui {
namespace {
namespace g=graphics;
std::uint32_t Type(void*){return 12;}
g::Scene2D& Scene(){auto* p=static_cast<g::Scene2D*>(Primary_UI_Scene_Pointer());if(!p)throw std::logic_error("IME requires UI scene");return *p;}
void Reserve(DynamicVectorClass<void*>& v,unsigned extra){const auto n=static_cast<std::uint64_t>(v.ActiveCount)+extra;if(n>0x3fffffff)throw std::length_error("IME render count");if(n>static_cast<unsigned>(v.VectorMax))foundation::resize_trivial_vector(&v,static_cast<unsigned>(n),false,true);}
void Detach(g::Draw_Primitive& p){g::Remove_Queued_Draw_Primitive(&p);if(p.Owner)leaf::Remove_From_Six_Render_Lists_CE(p.Owner,&p);p.Owner=nullptr;}
void Append(g::Scene2D& s,g::Draw_Primitive& p){foundation::append_trivial_vector(&s.Layers[4],static_cast<void*>(&p));p.Owner=&s;}
void Rollback(void* raw){auto& p=*static_cast<IME_Editbox*>(raw);for(auto& primitive:p.Primitives)g::Destroy_Draw_Primitive(&primitive);text::Destroy(&p.Buffer);Delete_Editbox(raw,0);}
}
void** IME_Editbox_Table(){static const auto table=[] {std::array<void*,31> t;std::copy_n(Editbox_Table(),31,t.begin());
#define E(n,f) t[n]=reinterpret_cast<void*>(&f)
 E(0,Delete_IME_Editbox);E(2,leaf::Handle_IME_Editbox_Message_ACY);E(6,leaf::Reset_IME_Span_UB);E(7,Type);E(8,Clone_IME_Editbox);E(9,Reattach_IME_Editbox);E(14,leaf::Handle_IME_Edit_Event_ACW);E(20,leaf::Set_IME_Editbox_Text_ACG);E(25,leaf::Enable_Ime_TZ);E(26,leaf::Clear_Editbox_Changed_TY);E(27,leaf::Refresh_IME_Edit_Text_ACW);
#undef E
 return t;}();return const_cast<void**>(table.data());}
void* Construct_IME_Editbox(void* raw){auto& p=*static_cast<IME_Editbox*>(raw);Construct_Editbox(raw);p.Base.Base.Vtable=IME_Editbox_Table();p.Buffer={};p.Draws={};p.Texts={};p.ExtraTexts={};unsigned made=0;bool buffer=false;
 try{text::Construct(&p.Buffer,1);buffer=true;for(auto& primitive:p.Primitives){g::Construct_Draw_Primitive(&primitive);++made;}Install_Render_Pointer_Vector(&p.Draws);Install_Render_Pointer_Vector(&p.Texts);Install_Render_Pointer_Vector(&p.ExtraTexts);p.Dirty=1;p.Composing=0;p.Buffer.Length=0;p.Buffer.Text[0]=0;p.Buffer.Dirty=1;p.Cursor=0;leaf::Update_Hook_Origin_KW(raw,0,0);p.Selection=p.FirstVisible=0;p.Flags=0;p.Mode=0x100;}
 catch(...){while(made)g::Destroy_Draw_Primitive(&p.Primitives[--made]);if(buffer)text::Destroy(&p.Buffer);Delete_Editbox(raw,0);throw;}return raw;}
void* Clone_IME_Editbox(void* raw){std::unique_ptr<void,decltype(&foundation::Deallocate)> block(game_stl::Game_New(sizeof(IME_Editbox)),foundation::Deallocate);Construct_IME_Editbox(block.get());try{Copy_Gadget_Fields(block.get(),raw);}catch(...){Rollback(block.get());throw;}return block.release();}
void Release_IME_Editbox_Members(void* raw){auto& p=*static_cast<IME_Editbox*>(raw);ime::Remove(raw);for(auto& primitive:p.Primitives)Detach(primitive);leaf::Destroy_Secondary_Render_Vector_Items_CU(raw,&p.Texts);leaf::Destroy_Secondary_Render_Vector_Items_CU(raw,&p.ExtraTexts);leaf::Destroy_Secondary_Render_Vector_Items_CU(raw,&p.Draws);Destroy_Render_Pointer_Vector(&p.ExtraTexts);Destroy_Render_Pointer_Vector(&p.Texts);Destroy_Render_Pointer_Vector(&p.Draws);for(unsigned i=4;i;--i)g::Destroy_Draw_Primitive(&p.Primitives[i-1]);Delete_Editbox(raw,0);text::Destroy(&p.Buffer);}
void* Delete_IME_Editbox(void* raw,std::uint32_t flags){try{leaf::Destroy_IME_Edit_ACW(raw);}catch(...){static_cast<IME_Editbox*>(raw)->Base.Base.Vtable=IME_Editbox_Table();throw;}if(flags&1)game_stl::Game_Delete(raw,sizeof(IME_Editbox));return raw;}
void Reattach_IME_Editbox(void* raw){g::Require_Draw_Queue_Mutation();auto& p=*static_cast<IME_Editbox*>(raw);Rebuild_Editbox(raw);auto& s=Scene();Reserve(s.Layers[4],5);leaf::Update_IME_Selection_NQ(raw);Detach(p.Base.Caret);for(auto& primitive:p.Primitives)Detach(primitive);Append(s,p.Primitives[3]);Append(s,p.Primitives[1]);Append(s,p.Primitives[2]);Append(s,p.Primitives[0]);Append(s,p.Base.Caret);}
void Reserve_IME_Render_Publication(void* raw){g::Require_Draw_Queue_Mutation();Reserve(*static_cast<DynamicVectorClass<void*>*>(raw),1);Reserve(Scene().Layers[4],1);}
void Publish_IME_Render(void* raw,void* primitive){foundation::append_trivial_vector(static_cast<DynamicVectorClass<void*>*>(raw),primitive);Append(Scene(),*static_cast<g::Draw_Primitive*>(primitive));}
REIMPL_REPLACE(0x1401f34d0,Delete_IME_Editbox);
}
