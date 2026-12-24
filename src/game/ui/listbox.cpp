#include "gui_manager_runtime.hpp"
#include "control_notification.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_lj/leaf_api_lj.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_vd/leaf_api_vd.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/render/draw_text.hpp"
#include "game/render/teletype_text.hpp"
#include <cstring>
#include "game/leaf/leaf_jb/leaf_api_jb.hpp"
#include "vertical_scrollbar.hpp"
#include "combobox.hpp"
#include "rc_control_parser.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include <cmath>
#include <xmmintrin.h>
#include <stdexcept>
#include "listbox.hpp"
#include "ui_scenes.hpp"
#include "dialog_storage.hpp"
#include "layout.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/render/render_thread.hpp"
#include "game/render/draw_queue.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_nw/leaf_api_nw.hpp"
#include "game/leaf/leaf_ue/leaf_api_ue.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_vj/leaf_api_vj.hpp"
#include "game/leaf/leaf_pr/leaf_api_pr.hpp"
#include "game/leaf/leaf_pl/leaf_api_pl.hpp"
#include "game/leaf/leaf_yb/leaf_api_yb.hpp"
#include "game/leaf/leaf_vk/leaf_api_vk.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include <algorithm>
#include <array>
#include <memory>
namespace engine::ui {
namespace {
namespace g=graphics;
std::uint32_t Type(void*){return 9;}
void Detach(g::Draw_Primitive& p){g::Remove_Queued_Draw_Primitive(&p);if(p.Owner)leaf::Remove_From_Six_Render_Lists_CE(p.Owner,&p);p.Owner=nullptr;}
void Detach_Row(Listbox_Row& row){Detach(row.Image.Base);for(auto* c=row.Columns.First;c!=row.Columns.Last;++c)if(c->Renderer)Detach(*static_cast<g::Draw_Primitive*>(c->Renderer));}
void Destroy_Row(Listbox_Row& row){leaf::Destroy_Owned_Record_Range_RC(row.Columns.First,row.Columns.Last);if(row.Columns.First)game_stl::Free_Storage(&row.Columns);g::Destroy_Texture_Rect(&row.Image);}
void Clear_Tiles(Listbox& p){while(p.Tiles.Last!=p.Tiles.First){g::Destroy_Texture_Rect(p.Tiles.Last-1);--p.Tiles.Last;}}
struct Delete{void operator()(void* p)const{Delete_Listbox(p,1);}};
}
void** Listbox_Table(){static const auto table=[] {std::array<void*,25> t;std::copy_n(Gadget_Base_Table(),25,t.begin());
#define E(n,f) t[n]=reinterpret_cast<void*>(&f)
    E(0,Delete_Listbox);E(4,leaf::GUIGadgetListboxClass_Set_Scale_NW);E(6,Attach_Listbox);E(7,Type);E(8,Clone_Listbox);E(9,Rebuild_Listbox);
    E(10,leaf::Set_List_Active_VJ);E(11,leaf::GUIGadgetListboxClass_Reset_Colors_PR);E(12,leaf::GUIGadgetListboxClass_Reset_Colors_PL);
    E(14,leaf::Handle_Listbox_Input_YB);E(15,leaf::Advance_Listbox_Reveal_VK);E(24,Reset_Listbox);
#undef E
    return t;}();return const_cast<void**>(table.data());}
void* Construct_Listbox(void* raw){auto& p=*static_cast<Listbox*>(raw);leaf::Construct_GUI_Gadget_LL(raw);p.Base.Vtable=Listbox_Table();p.Rows={};p.Tiles={};p.Identities={};unsigned primitives=0;bool map=false;
    try{g::Construct_Draw_Primitive(&p.Selection);++primitives;g::Construct_Draw_Primitive(&p.Hover);++primitives;foundation::Initialize_Identity_Map(&p.Identities);map=true;
        p.FirstVisible=p.VisibleCount=0;p.RowHeight=0;p.MarginX=p.MarginY=0;p.Active=1;p.SelectedEnabled=0;p.Selected=-1;p.Flagc8=1;p.Flagc9=0;p.Combo=p.Scrollbar=nullptr;p.UpdatingScrollbar=0;p.WaitForText=0;p.Revealing=0;p.Interval=p.Count=0;p.Ticks=0;p.Flag1a0=1;p.Flag1a1=0;Reset_Listbox(raw);
    }catch(...){if(map)foundation::Destroy_Identity_Map(&p.Identities);if(primitives>1)g::Destroy_Draw_Primitive(&p.Hover);if(primitives)g::Destroy_Draw_Primitive(&p.Selection);leaf::Destroy_Gui_Gadget_KJ(raw);throw;}return raw;}
void* Reset_Listbox(void* raw){g::Require_Draw_Queue_Mutation();auto& p=*static_cast<Listbox*>(raw);for(auto* tile=p.Tiles.First;tile!=p.Tiles.Last;++tile)Detach(tile->Base);Clear_Tiles(p);
    const auto visible=std::min<std::size_t>(std::max(p.Count,0),p.Rows.size());for(std::size_t i=0;i<visible;++i)if(p.Rows.First[i])Detach_Row(*p.Rows.First[i]);Detach(p.Selection);Detach(p.Hover);void* result=leaf::Reset_File_State_LT(raw);p.WaitForText=0;return result;}
void Destroy_Listbox_Rows(void* raw){auto& p=*static_cast<Listbox*>(raw);for(auto* at=p.Rows.First;at!=p.Rows.Last;++at)if(*at)Detach_Row(**at);
    while(p.Rows.Last!=p.Rows.First){auto* row=p.Rows.Last[-1];if(row){Destroy_Row(*row);game_stl::Game_Delete(row,sizeof(Listbox_Row));}--p.Rows.Last;}
}
void* Delete_Listbox(void* raw,std::uint32_t flags){auto& p=*static_cast<Listbox*>(raw);p.Base.Vtable=Listbox_Table();Reset_Listbox(raw);leaf::Clear_Listbox_Rows_VK(raw,0);
    p.FirstVisible=p.VisibleCount=0;p.RowHeight=0;p.Combo=p.Scrollbar=nullptr;p.UpdatingScrollbar=0;p.Revealing=0;p.Count=0;p.Flag1a0=p.Flag1a1=0;p.Selected=-1;p.Flagc8=1;
    foundation::Destroy_Identity_Map(&p.Identities);g::Destroy_Draw_Primitive(&p.Hover);g::Destroy_Draw_Primitive(&p.Selection);Clear_Tiles(p);if(p.Tiles.First)game_stl::Free_Storage(&p.Tiles);if(p.Rows.First)game_stl::Free_Storage(&p.Rows);leaf::Destroy_Gui_Gadget_KJ(raw);if(flags&1)game_stl::Game_Delete(raw,sizeof(Listbox));return raw;}
void* Clone_Listbox(void* raw){std::unique_ptr<void,decltype(&foundation::Deallocate)> block(game_stl::Game_New(sizeof(Listbox)),foundation::Deallocate);Construct_Listbox(block.get());std::unique_ptr<void,Delete> owned(block.release());Copy_Gadget_Fields(owned.get(),raw);return owned.release();}
void Rebuild_Listbox(void* raw){
    g::Require_Draw_Queue_Mutation();auto& p=*static_cast<Listbox*>(raw);if(!p.Base.Parent || !static_cast<Dialog*>(p.Base.Parent)->Owner)throw std::logic_error("Listbox requires GUI dialog");
    std::unique_ptr<void,Delete> owned(Clone_Listbox(raw));auto& stage=*static_cast<Listbox*>(owned.get());stage.Base.Parent=p.Base.Parent;stage.RowHeight=p.RowHeight;stage.MarginX=p.MarginX;stage.MarginY=p.MarginY;leaf::Build_Listbox_Frame_TR(&stage);
    for(auto* at=p.Tiles.First;at!=p.Tiles.Last;++at)Detach(at->Base);Clear_Tiles(p);if(p.Tiles.First)game_stl::Free_Storage(&p.Tiles);
    const auto visible=std::min<std::size_t>(std::max(p.Count,0),p.Rows.size());for(std::size_t i=0;i<visible;++i)if(p.Rows.First[i])Detach_Row(*p.Rows.First[i]);Detach(p.Selection);Detach(p.Hover);
    p.Tiles=stage.Tiles;stage.Tiles={};g::Assign_Draw_Primitive(&p.Selection,&stage.Selection);g::Assign_Draw_Primitive(&p.Hover,&stage.Hover);
}
void Attach_Listbox(void* raw,void* parent){
    auto& p=*static_cast<Listbox*>(raw);auto& dialog=*static_cast<Dialog*>(parent);if(!dialog.Owner)throw std::logic_error("Listbox attachment requires GUI owner");std::uint32_t pixels[4]{};
    const float sw=Layout_Mode()?static_cast<float>(Layout_Render_Width()):1024.f,sh=Layout_Mode()?static_cast<float>(Layout_Render_Height()):768.f;if(!std::isfinite(sw)||!std::isfinite(sh)||sw<=0||sh<=0)throw std::invalid_argument("Invalid listbox attachment dimensions");
    leaf::Read_Override_Values_KW(dialog.Owner,&p.Base.Name,0x48,pixels);const float marginX=(static_cast<float>(pixels[2])+static_cast<float>(pixels[2]))/sw;leaf::Read_Override_Values_KW(dialog.Owner,&p.Base.Name,0x4a,pixels);const float marginY=(static_cast<float>(pixels[3])+static_cast<float>(pixels[3]))/sh;
    Dialog_Style style{};style.Name.Capacity=7;struct Cleanup{Dialog_Style& Value;~Cleanup(){game_stl::Tidy(&Value.Name);}} cleanup{style};const auto* name=p.Combo?&static_cast<Combobox*>(p.Combo)->Base.Name:&p.Base.Name;Assign_Dialog_Style(&style,leaf::Find_Override_Record_KW(dialog.Owner,dialog.Id,name,11));
    const float row=leaf::Field_Over_Probe_Ratio(style.Font,style.Flag4c,style.Flag4d);if(!std::isfinite(row)||row<=0)throw std::invalid_argument("Invalid listbox row height");const float border=marginY+marginY;const auto count=_mm_cvtt_ss2si(_mm_set_ss((p.Base.Geometry[3]-border)/row));const float height=static_cast<float>(count)*row+border;const auto pixelHeight=_mm_cvtt_ss2si(_mm_set_ss(height*768.f));
    std::unique_ptr<void,decltype(&foundation::Deallocate)> memory(game_stl::Game_New(sizeof(Vertical_Scrollbar)),foundation::Deallocate);Construct_Vertical_Scrollbar(memory.get());std::unique_ptr<void,RC_Control_Delete> owned(memory.release());auto& scroll=*static_cast<Vertical_Scrollbar*>(owned.get());scroll.Base.Style=14;scroll.Base.Id=0;leaf::Assign_String_TA(&scroll.Base.Name,"Child VScrollbar",16);
    leaf::Read_Override_Values_KW(dialog.Owner,&scroll.Base.Name,0x30,pixels);const float width=pixels[2]/1024.f;leaf::Read_Override_Values_KW(dialog.Owner,&p.Base.Name,0x49,pixels);scroll.Base.Geometry[0]=((p.Base.Geometry[0]+p.Base.Geometry[2])-width)-pixels[2]/1024.f;scroll.Base.Geometry[1]=p.Base.Geometry[1];scroll.Base.Geometry[2]=width;scroll.Base.Geometry[3]=height;scroll.Base.Pixels[2]=_mm_cvtt_ss2si(_mm_set_ss(width*1024.f));scroll.Base.Pixels[3]=pixelHeight;scroll.Base.Pixels[0]=(p.Base.Pixels[0]-scroll.Base.Pixels[2])+scroll.Base.Pixels[2];scroll.Base.Pixels[1]=p.Base.Pixels[1];scroll.Target=raw;
    Dialog_Child_Transaction transaction(dialog);Publish_RC_Control(dialog,&scroll);owned.release();reinterpret_cast<void(*)(void*,void*)>(scroll.Base.Vtable[6])(&scroll,parent);
    p.MarginX=marginX;p.MarginY=marginY;p.RowHeight=row;p.VisibleCount=count;p.Base.Geometry[3]=height;p.Base.Pixels[3]=pixelHeight;p.Base.Geometry[2]-=width;p.Base.Pixels[2]-=scroll.Base.Pixels[2];p.Scrollbar=&scroll;leaf::Reset_Owner_Span_SG(raw,parent);transaction.Commit();
}

}

namespace engine::ui {
void Initialize_Listbox_Text_Gap() noexcept {Listbox_Text_Gap()=3.0f/1024.0f;}
float& Listbox_Text_Gap() noexcept {static float value=3.0f/1024.0f;return value;}
void Add_Listbox_Row(void* raw,const game_stl::Vector<Listbox_Column>& columns,std::uint32_t id,std::uint32_t data,std::uint8_t select,std::uint8_t refresh,const char* image,bool clip,const float* initialForeground,const float* initialBackground){
    auto& p=*static_cast<Listbox*>(raw);if(columns.First==columns.Last)return;auto* dialog=static_cast<Dialog*>(p.Base.Parent);if(!dialog || !dialog->Owner)throw std::logic_error("Listbox row requires GUI dialog");
    void* existing=nullptr;leaf::Find_Node_By_Dword_Key_JK(&p.Identities,&existing,&id);if(existing!=p.Identities.sentinel)return;
    Dialog_Style style{};style.Name.Capacity=7;Control_Wide_Guard styleText(style.Name);Assign_Dialog_Style(&style,leaf::Find_Override_Record_KW(dialog->Owner,dialog->Id,p.Combo?&static_cast<Combobox*>(p.Combo)->Base.Name:&p.Base.Name,11));
    game_stl::WString reference{};reference.Capacity=7;Control_Wide_Guard referenceText(reference);leaf::Assign_Wide_Text_TC(&reference,L"W",1);
    const float glyph=leaf_f::Measure_Text_Width_Ratio(reinterpret_cast<const std::wstring*>(&reference),style.Font,0);const float x=dialog->X+p.Base.Geometry[0]+p.MarginX;
    std::uint32_t left=0,top=0,width=0,height=0;float iw=0,ih=0;
    if(image && leaf::Find_Name_Values_KQ(static_cast<unsigned char*>(dialog->Owner)+0xa0,image,&left,&top,&width,&height)){
        const float sw=Layout_Mode()?static_cast<float>(Layout_Render_Width()):1024.f,sh=Layout_Mode()?static_cast<float>(Layout_Render_Height()):768.f;
        if(!width || !(sw>0) || !(sh>0))throw std::invalid_argument("Invalid listbox row image dimensions");iw=glyph;ih=(((height/sh)*glyph)*sw)/width;
    }
    if(ih>p.RowHeight){iw*=p.RowHeight/ih;ih=p.RowHeight;}
    std::unique_ptr<void,decltype(&foundation::Deallocate)> block(game_stl::Game_New(sizeof(Listbox_Row)),foundation::Deallocate);auto* row=static_cast<Listbox_Row*>(block.get());std::memset(row,0,sizeof(*row));
    g::Construct_Texture_Rect_Resource(&row->Image,(glyph*.5f+x)-iw*.5f,0,iw,ih,*reinterpret_cast<void**>(static_cast<unsigned char*>(dialog->Owner)+0xb0));
    struct RowDelete {void operator()(Listbox_Row* r)const{Destroy_Row(*r);game_stl::Game_Delete(r,sizeof(*r));}};std::unique_ptr<Listbox_Row,RowDelete> owned(row);block.release();row->Id=static_cast<std::int32_t>(id);row->Data=data;
    g::Set_Texture_Rect_Pixels(&row->Image,left,top,width,height);if(!clip && !image)g::Set_Draw_Extent(&row->Image,0,0);row->Image.Base.Opacity=dialog->Fade;
    const auto count=columns.size();if(count>SIZE_MAX/sizeof(Listbox_Column))throw std::length_error("Listbox column count");row->Columns.First=static_cast<Listbox_Column*>(game_stl::Allocate_Bytes(count*sizeof(Listbox_Column)));row->Columns.Last=row->Columns.First;row->Columns.End=row->Columns.First+count;
    for(auto* source=columns.First;source!=columns.Last;++source){auto& column=*row->Columns.Last++;column={};column.Text.Capacity=7;leaf::Assign_Wide_Text_TC(&column.Text,source->Text.c_str(),source->Text.Size);std::memcpy(column.Foreground,source->Foreground,16);std::memcpy(column.Background,source->Background,16);column.Position=source->Position;
        game_stl::WString clipped{};clipped.Capacity=7;Control_Wide_Guard clippedText(clipped);leaf::Assign_Wide_Text_TC(&clipped,column.Text.c_str(),column.Text.Size);
        const float available=p.Base.Geometry[2]-(p.MarginX+p.MarginX)-row->Image.Base.Width-Listbox_Text_Gap();if(clip && available>0)while(clipped.Size && leaf_f::Measure_Text_Width_Ratio(reinterpret_cast<const std::wstring*>(&clipped),style.Font,style.Flag4d)>available){--clipped.Size;const_cast<wchar_t*>(clipped.c_str())[clipped.Size]=0;}
        const auto* primary=initialForeground?initialForeground:column.Foreground;const auto* secondary=initialBackground?initialBackground:column.Background;
        const auto bytes=p.WaitForText?sizeof(g::Teletype_Text):sizeof(g::Draw_Text);std::unique_ptr<void,decltype(&foundation::Deallocate)> text(game_stl::Game_New(bytes),foundation::Deallocate);const float start=row->Image.Base.Width+x+Listbox_Text_Gap()+column.Position*p.Base.Geometry[2];
        if(p.WaitForText)g::Construct_Teletype_Text(text.get(),&clipped,start,0,primary,style.Font,style.Flag4c,style.Flag4d,p.Rate,0,0);else g::Construct_Draw_Text_Positioned(text.get(),&clipped,start,0,primary,style.Font,style.Flag4c,style.Flag4d);
        column.Renderer=text.release();reinterpret_cast<void(*)(void*,const float*)>((*static_cast<void***>(column.Renderer))[24])(column.Renderer,primary);reinterpret_cast<void(*)(void*,const float*)>((*static_cast<void***>(column.Renderer))[25])(column.Renderer,secondary);reinterpret_cast<void(*)(void*,float)>((*static_cast<void***>(column.Renderer))[8])(column.Renderer,dialog->Fade);
    }
    // Stage row-vector growth before the hash entry can publish this row.
    game_stl::Vector<Listbox_Row*> growth{};struct Growth {game_stl::Vector<Listbox_Row*>& V;~Growth(){if(V.First)game_stl::Free_Storage(&V);}} cleanup{growth};
    if(p.Rows.Last==p.Rows.End){const auto capacity=std::max<std::uint64_t>(p.Rows.size()+1,p.Rows.capacity()+p.Rows.capacity()/2);growth.First=static_cast<Listbox_Row**>(game_stl::Allocate_Bytes(capacity*sizeof(Listbox_Row*)));growth.Last=growth.First+p.Rows.size();growth.End=growth.First+capacity;if(p.Rows.size())std::memcpy(growth.First,p.Rows.First,p.Rows.size()*sizeof(Listbox_Row*));}
    struct Result {void* Node;std::uint8_t Inserted;std::uint8_t Pad[7];} result{};leaf::Insert_Id_Pointer_LJ(&p.Identities,&result,&id);
    *reinterpret_cast<Listbox_Row**>(static_cast<std::uint8_t*>(result.Node)+0x18)=row;if(growth.First){if(p.Rows.First)game_stl::Free_Storage(&p.Rows);p.Rows=growth;growth={};}*p.Rows.Last++=owned.release();
    auto previous=p.Count;if(!previous){p.Selected=0;p.FirstVisible=0;}if(select==1 && p.Flagc8==1){p.Selected=previous;p.SelectedEnabled=1;p.FirstVisible=std::max(previous-p.VisibleCount+1,0);}
    if(!p.Revealing){p.Count=previous+1;if(!select && p.VisibleCount+p.FirstVisible==previous)++p.FirstVisible;if(refresh==1)leaf::Update_List_Row_Rendering_VD(raw);leaf::Refresh_Listbox_Scrollbar_OU(raw);}
}
}
