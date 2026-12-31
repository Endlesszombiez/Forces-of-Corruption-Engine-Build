#include "game/modes/collision_grid.hpp"
#include "game/modes/perception_grid_lists.hpp"
#include <string>
#include "game/ui/dialog_activity.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/ai/budget_category.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/production/request_identity.hpp"
#include "game/leaf/leaf_t/leaf_api_t.hpp"
#include "game/leaf/leaf_l/keyed_lookup.hpp"
#include "game/ai/perception_manager.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/render/model_link.hpp"
#include "game/render/frame_lifecycle.hpp"
#include "game/gameobject/movement_layer.hpp"
#include "game/players/index_lookup.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/net/broadcaster.hpp"
#include "game/render/weather_system.hpp"
#include "game/ai/personality_manager.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/ui/checkbox.hpp"
#include "game/ui/checkbox.hpp"
#include "game/ui/control_images.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/lua/cleanup.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/ui/custom_image.hpp"
#include "game/ui/layout.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/render/draw_text.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/render/player_palette.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/camera_fitting.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/static_templates.hpp"
#include "core/hook.hpp"
#include "game/ui/listbox.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/leaf/leaf_bi/leaf_api_bi.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include <d3d9.h>
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include <intrin.h>
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_oa/leaf_api_oa.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_qc/leaf_api_qc.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include <bit>
#include "game/leaf/leaf_mn/leaf_api_mn.hpp"
#include <cstddef>
#include <cstdint>
namespace {
// Original names unknown; fields are established by 0x140188db0.
struct Mesh_TV {
 std::uint8_t pad0[0x20]; std::int32_t Vertex_Count; std::uint32_t Primitive_Count; std::int32_t Format;
 std::uint8_t pad2c[0x44]; void* Indices; IDirect3DVertexBuffer9* Vertex_Buffer;
 std::uint8_t pad80[0x20]; void* Snapshot;
};
static_assert(offsetof(Mesh_TV,Vertex_Count)==0x20);
static_assert(offsetof(Mesh_TV,Primitive_Count)==0x24);
static_assert(offsetof(Mesh_TV,Format)==0x28);
static_assert(offsetof(Mesh_TV,Indices)==0x70);
static_assert(offsetof(Mesh_TV,Vertex_Buffer)==0x78);
static_assert(offsetof(Mesh_TV,Snapshot)==0xa0);
struct Enabled_TV { std::uint8_t pad0[0x41]; bool Enabled; };
static_assert(offsetof(Enabled_TV,Enabled)==0x41);
struct Ground_Type_TV { std::uint8_t pad0[0x23bc]; float Height_Offset; };
struct Ground_Mode_TV { std::uint8_t pad0[0x2a8]; std::int32_t Mode; };
struct Ground_Object_TV {
 std::uint8_t pad0[0x8c]; float Angle;
 std::uint8_t pad90[0x18]; Ground_Mode_TV* Mode;
 std::uint8_t padb0[0x1e8]; Ground_Type_TV* Type;
};
struct Ground_Holder_TV { std::uint8_t pad0[0x28]; Ground_Object_TV* Object; };
static_assert(offsetof(Ground_Type_TV,Height_Offset)==0x23bc);
static_assert(offsetof(Ground_Mode_TV,Mode)==0x2a8);
static_assert(offsetof(Ground_Object_TV,Angle)==0x8c);
static_assert(offsetof(Ground_Object_TV,Mode)==0xa8);
static_assert(offsetof(Ground_Object_TV,Type)==0x298);
static_assert(offsetof(Ground_Holder_TV,Object)==0x28);
struct Render_Rect_TV { std::uint8_t Storage[0x90]; };
struct Gadget_Render_TV {
 std::uint8_t pad0[0x98]; std::uint8_t First[0xa0]; game_stl::Vector<Render_Rect_TV> Rects;
 std::uint8_t Optional[0x78]; void* Reference; std::uint8_t pad1d0[0x10];
 std::uint8_t Second[0xc8]; bool Optional_Active;
};
static_assert(offsetof(Gadget_Render_TV,First)==0x98);
static_assert(offsetof(Gadget_Render_TV,Rects)==0x138);
static_assert(offsetof(Gadget_Render_TV,Optional)==0x150);
static_assert(offsetof(Gadget_Render_TV,Reference)==0x1c8);
static_assert(offsetof(Gadget_Render_TV,Second)==0x1e0);
static_assert(offsetof(Gadget_Render_TV,Optional_Active)==0x2a8);
}
namespace leaf {
void Issue_Selected_Order_Prepend_TV(void* self) { Issue_Selected_Object_Order_TN(self,1); }
REIMPL_REPLACE(0x1402fdcd0,leaf::Issue_Selected_Order_Prepend_TV);
void Draw_Vertex_Snapshot_TV(void* self) {
 auto* mesh=static_cast<Mesh_TV*>(self);
 if (!mesh->Snapshot) {
  void* vertices=nullptr;
  // IDirect3DVertexBuffer9 slot 11: Lock (D3DLOCK_READONLY).
  if (FAILED(engine::graphics::frames::Before_Mesh_Read()) ||
      FAILED(mesh->Vertex_Buffer->Lock(0,0,&vertices,D3DLOCK_READONLY))) return;
  void* snapshot=game_stl::Game_New(0x28);
  if(snapshot) snapshot=Init_Vertex_Snapshot(snapshot);
  mesh->Snapshot=snapshot;
  Decode_Vertex_Arrays_QI(snapshot,vertices,mesh->Vertex_Count,mesh->Format);
  // IDirect3DVertexBuffer9 slot 12: Unlock.
  mesh->Vertex_Buffer->Unlock();
 }
 Draw_Single_Matrix_Mesh_TE(mesh->Snapshot,mesh->Indices,mesh->Primitive_Count);
}
REIMPL_REPLACE(0x140188db0,leaf::Draw_Vertex_Snapshot_TV);
void* Return_Enabled_Bool_TV(void* self) {
 // LuaValue<bool,5> slots 0/1 are AddRef/Release (0x1401f92b0/0x1401f92c0).
 auto* value=luascript::New_Bool(static_cast<Enabled_TV*>(self)->Enabled);
 if(!value) return nullptr;
 auto* result=luascript::Alloc_Lua_Table(); luascript::Push(result,value); return result;
}
REIMPL_REPLACE(0x140511a20,leaf::Return_Enabled_Bool_TV);
void* Return_Last_Player_Bool_TV() {
 auto* value=static_cast<luascript::LuaBool*>(game_stl::Game_New(0x18));
 if(!value) return nullptr;
 return engine::lua::With_Cleanup(&value,+[](void* slot) noexcept {auto* p=*static_cast<luascript::LuaBool**>(slot);if(p)game_stl::Game_Delete(p,0x18);},[&]()->void* {
 void* player=*engine::modes::Manager_Field<void*,0x38>();
 std::int32_t id;
 if(player) {
  // signature from call site 0x14069e720: rcx and rdx both contain player; eax read.
  using Get=std::int32_t(*)(void*,void*);
  id=(*static_cast<Get**>(player))[28](player,player);
  player=*engine::modes::Manager_Field<void*,0x38>();
 } else id=*engine::modes::Manager_Field<std::int32_t,0x1c>();
 bool enabled=true;
 if(id) enabled=leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(),player)!=nullptr;
 value->RefCount=0; engine::lua::Initialize_Bool_Header(value); value->Value=enabled;
 auto* ready=value;value=nullptr;return luascript::Return_Variable(nullptr,ready);
 });
}
REIMPL_REPLACE(0x14069e6e0,leaf::Return_Last_Player_Bool_TV);
void Snap_Object_To_Ground_TV(void* self,const float* position) {
 auto* holder=static_cast<Ground_Holder_TV*>(self);
 float pos[3]={position[0],position[1],position[2]}; float height=0,slope_a=0,slope_b=0;
 auto* object=holder->Object;
 if(Compute_Ground_Height_And_Slopes_TO(pos,&height,&slope_a,&slope_b,object->Angle,object->Type)) {
  object=holder->Object;
  pos[2]=height;
  if(object->Mode && object->Mode->Mode==1) pos[2]=height+object->Type->Height_Offset;
  float slopes[3]={slope_b,slope_a,object->Angle}; Set_Object_Position_Pair(object,slopes);
 }
 Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(holder->Object),pos,0);
}
REIMPL_REPLACE(0x14042d6a0,leaf::Snap_Object_To_Ground_TV);
std::int32_t Initialize_Language_Names_TV() {
 // RIP targets verified against the UTF-16 strings and empty-string constant.
 constexpr std::uintptr_t names[]={0x1408511f0,0x140851200,0x140851210,0x140851220,0x140851230,0x140851240,0x140851258,0x140851268,0x140851278,0x140851288,0x140851298};
 constexpr std::uint64_t lengths[]={7,6,6,7,7,8,6,7,7,6,4};
 auto* strings=reimpl::at<game_stl::WString>(0x140a14030);
 for(std::size_t i=0;i<11;++i) {
  if(i) { strings[i].Size=0; strings[i].Capacity=7; *reinterpret_cast<std::uint64_t*>(strings[i].Buffer)=0; }
  Assign_Wide_Text_TC(&strings[i],reimpl::at<wchar_t>(names[i]),lengths[i]);
 }
 return reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(0x1407ecd70));
}
REIMPL_REPLACE(0x140014860,leaf::Initialize_Language_Names_TV);
void* Clear_Gadget_Render_Entries_TV(void* self) {
    return engine::ui::Clear_Custom_Image(self);
}
REIMPL_REPLACE(0x1401eb4e0,leaf::Clear_Gadget_Render_Entries_TV);
}

namespace {
struct Goal_Threshold_TV { std::uint8_t pad0[0x30]; std::int32_t Frame; std::uint8_t pad34[4]; void* Goals; std::uint64_t First,Second; float Delta; };
static_assert(offsetof(Goal_Threshold_TV,Frame)==0x30);
static_assert(offsetof(Goal_Threshold_TV,Goals)==0x38);
static_assert(offsetof(Goal_Threshold_TV,First)==0x40);
static_assert(offsetof(Goal_Threshold_TV,Second)==0x48);
static_assert(offsetof(Goal_Threshold_TV,Delta)==0x50);
struct Pair_TV { float X,Y; };
static_assert(sizeof(Pair_TV)==8);
struct Oriented_Rect_TV { float AxisX,AxisY,OtherX,OtherY,CenterX,CenterY,ExtentX,ExtentY; };
static_assert(offsetof(Oriented_Rect_TV,AxisX)==0);
static_assert(offsetof(Oriented_Rect_TV,AxisY)==4);
static_assert(offsetof(Oriented_Rect_TV,OtherX)==8);
static_assert(offsetof(Oriented_Rect_TV,OtherY)==12);
static_assert(offsetof(Oriented_Rect_TV,CenterX)==16);
static_assert(offsetof(Oriented_Rect_TV,CenterY)==20);
static_assert(offsetof(Oriented_Rect_TV,ExtentX)==24);
static_assert(offsetof(Oriented_Rect_TV,ExtentY)==28);
}
namespace leaf {
void* Return_Goal_Threshold_Bool_TV(void* self) {
 auto* owner=static_cast<Goal_Threshold_TV*>(self);
 const bool changed=Add_Goal_Value_CX(owner->Goals,owner->First,owner->Second,owner->Delta);
 auto* value=static_cast<luascript::LuaBool*>(game_stl::Game_New(0x18));
 if(!value) return nullptr;
 value->RefCount=0; engine::lua::Initialize_Bool_Header(value);
 value->Value=changed || owner->Frame<=*engine::simulation::Synchronizer_Field<std::int32_t,0x0>();
 // LuaValue<bool,5> slots 0/1, 0x1401f92b0/0x1401f92c0.
 auto* table=luascript::Alloc_Lua_Table(); luascript::Push(table,value); return table;
}
REIMPL_REPLACE(0x140699eb0,leaf::Return_Goal_Threshold_Bool_TV);
float* Compute_Oriented_Rect_Bounds_TV(const void* self,float* result) {
 auto* rect=static_cast<const Oriented_Rect_TV*>(self);
 game_stl::Vector<Pair_TV> corners{};
 Pair_TV corner;
 corner.X=(rect->ExtentY*rect->OtherX+rect->ExtentX*rect->AxisX)+rect->CenterX;
 corner.Y=(rect->ExtentX*rect->AxisY+rect->ExtentY*rect->OtherY)+rect->CenterY;
 Insert_Pair32_SY(&corners,nullptr,&corner);
 corner.Y=(rect->ExtentX*rect->AxisY-rect->ExtentY*rect->OtherY)+rect->CenterY;
 corner.X=(rect->ExtentX*rect->AxisX-rect->ExtentY*rect->OtherX)+rect->CenterX;
 auto append=[&] { if(corners.Last==corners.End) Insert_Pair32_SY(&corners,corners.Last,&corner); else { *corners.Last=corner; ++corners.Last; } };
 append();
 corner.Y=((-rect->ExtentX)*rect->AxisY+rect->ExtentY*rect->OtherY)+rect->CenterY;
 corner.X=(rect->ExtentY*rect->OtherX+(-rect->ExtentX)*rect->AxisX)+rect->CenterX;
 append();
 corner.Y=((-rect->ExtentX)*rect->AxisY+(-rect->ExtentY)*rect->OtherY)+rect->CenterY;
 corner.X=((-rect->ExtentY)*rect->OtherX+(-rect->ExtentX)*rect->AxisX)+rect->CenterX;
 append();
 result[0]=0; result[1]=0; result[2]=0; result[3]=0;
 auto count=corners.size();
 if(count>=2) {
  // MINSS/MAXSS select the second operand for unordered comparisons and equality.
  float minx=corners.First[0].X<corners.First[1].X?corners.First[0].X:corners.First[1].X;
  float maxx=corners.First[0].X>corners.First[1].X?corners.First[0].X:corners.First[1].X;
  float miny=corners.First[0].Y<corners.First[1].Y?corners.First[0].Y:corners.First[1].Y;
  float maxy=corners.First[0].Y>corners.First[1].Y?corners.First[0].Y:corners.First[1].Y;
  for(std::uint32_t i=2;i<count;++i) {
   const auto& c=corners.First[i];
   if(!(c.X>minx))minx=c.X; if(!(maxx>c.X))maxx=c.X;
   if(!(c.Y>miny))miny=c.Y; if(!(maxy>c.Y))maxy=c.Y;
  }
  result[0]=minx; result[1]=miny; result[2]=maxx-minx; result[3]=maxy-miny;
 }
 if(corners.First) game_stl::Free_Storage(&corners);
 return result;
}
REIMPL_REPLACE(0x14020dd40,leaf::Compute_Oriented_Rect_Bounds_TV);
}


namespace {
struct Triple_TV { float X,Y,Z; };
static_assert(sizeof(Triple_TV)==12);
struct Triple_Pair_TV { game_stl::Vector<Triple_TV> Points,Other; };
static_assert(sizeof(Triple_Pair_TV)==0x30);
static_assert(offsetof(Triple_Pair_TV,Points)==0);
static_assert(offsetof(Triple_Pair_TV,Other)==0x18);
struct Box_TV { float X,Y,Z,HalfX,HalfY,HalfZ; };
static_assert(offsetof(Box_TV,X)==0);
static_assert(offsetof(Box_TV,Y)==4);
static_assert(offsetof(Box_TV,Z)==8);
static_assert(offsetof(Box_TV,HalfX)==12);
static_assert(offsetof(Box_TV,HalfY)==16);
static_assert(offsetof(Box_TV,HalfZ)==20);
struct Height_TV { std::uint8_t pad0[8]; float Height; };
static_assert(offsetof(Height_TV,Height)==8);
}
namespace leaf {
void Build_Box_Planes_TV(void* self,const void* box,const void* height) {
    engine::graphics::Build_Fitting_Polygons(self,box,height);
}
}

namespace {
struct Track_Data_TV { float Origin[3],Scale[3]; game_stl::Vector<std::uint8_t> Records; game_stl::Vector<std::uint16_t> Words; };
static_assert(offsetof(Track_Data_TV,Origin)==0);
static_assert(offsetof(Track_Data_TV,Scale)==0xc);
static_assert(offsetof(Track_Data_TV,Records)==0x18);
static_assert(offsetof(Track_Data_TV,Words)==0x30);
struct Weight_Node_TV { Weight_Node_TV* Next; Weight_Node_TV* Prev; std::int32_t Id; };
static_assert(offsetof(Weight_Node_TV,Next)==0);
static_assert(offsetof(Weight_Node_TV,Id)==0x10);
struct Weight_List_TV { std::uint8_t pad0[0x10]; Weight_Node_TV* Head; };
static_assert(offsetof(Weight_List_TV,Head)==0x10);
struct Weights_TV { std::uint8_t pad0[0x90]; float* Values; std::int32_t Count; };
static_assert(offsetof(Weights_TV,Values)==0x90);
static_assert(offsetof(Weights_TV,Count)==0x98);
struct Type_Names_TV { std::uint8_t pad0[0xf8]; game_stl::String Name; };
static_assert(offsetof(Type_Names_TV,Name)==0xf8);
struct Upgrade_Types_TV { std::uint8_t pad0[0x128]; Type_Names_TV* First; std::uint8_t pad130[0x10]; Type_Names_TV* Second; };
static_assert(offsetof(Upgrade_Types_TV,First)==0x128);
static_assert(offsetof(Upgrade_Types_TV,Second)==0x140);
struct Upgrade_Owner_TV { std::uint8_t pad0[0xb8]; Upgrade_Types_TV* Types; };
static_assert(offsetof(Upgrade_Owner_TV,Types)==0xb8);
}
namespace leaf {
void Load_Track_Data_TV(void* self,void* input) {
 auto* owner=static_cast<Track_Data_TV*>(self); auto* reader=static_cast<ChunkReaderClass*>(input);
 std::int32_t count=-1,words=-1;
 while(reader->Open_Micro_Chunk()) {
  switch(reader->Cur_Micro_Chunk_Id()) {
   case 0: reader->Read_Three_Dwords(owner->Origin,nullptr); break;
   case 1: reader->Read_Three_Dwords(owner->Scale,nullptr); break;
   case 2: reader->Read_Dword(&count,nullptr); break;
   case 3: reader->Read_Dword(&words,nullptr); break;
  }
  reader->Close_Micro_Chunk();
 }
 Resize_Records10_TA(&owner->Records,static_cast<std::uint64_t>(static_cast<std::int64_t>(count)));
 auto n=static_cast<std::uint64_t>(static_cast<std::int64_t>(words)); auto& vector=owner->Words;
 auto size=vector.size();
 if(n<size) vector.Last=vector.First+n;
 else if(size<n) {
  // Original r8 points at uninitialized home storage; the recovered grow helper ignores it.
  if(n>vector.capacity()) Grow_Word_Vector_TC(&vector,n);
  else { std::memset(vector.Last,0,(n-size)*2); vector.Last+=n-size; }
 }
}
REIMPL_REPLACE(0x1401a2f50,leaf::Load_Track_Data_TV);
void Refresh_Object_Weights_TV(void* self) {
 void* player=*engine::modes::Manager_Field<void*,0x38>();
 std::int32_t mode;
 if(player) {
  // signature from call site 0x1404098f0: only rcx is defined; eax read, slot 28.
  using Get=std::int32_t(*)(void*); mode=(*static_cast<Get**>(player))[28](player);
 } else mode=*engine::modes::Manager_Field<std::int32_t,0x1c>();
 if(mode!=1)return;
 auto* source=*reinterpret_cast<Weight_List_TV**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Weather_Category));
 game_stl::Vector<std::int32_t> ids{};
 for(auto* node=source->Head->Next;node!=source->Head;node=node->Next) {
  if(ids.Last==ids.End) Insert_Dword_SW(&ids,ids.Last,&node->Id);
  else { *ids.Last=node->Id; ++ids.Last; }
 }
 auto* owner=static_cast<Weights_TV*>(self); auto count=static_cast<std::int32_t>(ids.size());
 if(count!=owner->Count) {
  game_stl::Game_Delete(owner->Values,0); owner->Values=nullptr; owner->Count=count;
  auto n=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
  owner->Values=reimpl::call<float*>(0x140769c9c,n>UINT64_MAX/4?UINT64_MAX:n*4);
 }
 for(std::int64_t i=0;i<count;++i) {
  // Private recovered helper's exact ABI: (Float_Map_Owner*, int32, Float_Map_Object*).
  float weight=reimpl::original<float(*)(void*,std::int32_t,void*)>(0x140468630)(static_cast<void*>(&engine::graphics::Weather_System()),static_cast<std::int32_t>(i),nullptr);
  if(weight<=0.0001f)weight=1.0f; owner->Values[i]=weight;
 }
 if(ids.First)game_stl::Free_Storage(&ids);
}
REIMPL_REPLACE(0x1404098d0,leaf::Refresh_Object_Weights_TV);
void* Find_Affordable_Upgrade_Type_TV(void*,void* object,std::uint8_t first,float limit,float scale) {
 auto* types=static_cast<Upgrade_Owner_TV*>(object)->Types;
 auto* current=first?types->First:types->Second;
 // The type directory owns the names. Use a call-local copy for each lower
 // tier so nested auto-resolve calls cannot overwrite another lookup.
 std::string name;
 while(current) {
  const float value=Get_Type_Scaled_Value_MC(current)*scale;
  if(!(value>limit))return current; // COMISS/JBE includes unordered.
  if(!current->Name.Size)return nullptr;
  name.assign(current->Name.c_str(),current->Name.Size);
  name.back()=static_cast<char>(static_cast<unsigned char>(name.back())-1);
  current=static_cast<Type_Names_TV*>(Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),name.c_str()));
 }
 return nullptr;
}
REIMPL_REPLACE(0x1403f88b0,leaf::Find_Affordable_Upgrade_Type_TV);
}

namespace {
// GUIGadgetCheckboxClass, RTTI vtable 0x140850920; clone fields from 0x1401f0a00.
struct Checkbox_TV {
 void* Vtable; std::uint32_t Id; std::uint8_t padc[4]; game_stl::String Name;
 std::uint32_t Kind; float Rect[4]; float X,Y,Width,Height; std::uint8_t pad54[4]; game_stl::WString Text;
 std::uint8_t pad78; std::uint8_t Visible; std::uint8_t pad7a[0x1e]; std::uint8_t Checked;
 std::uint8_t pad99[7]; Render_Rect_TV Texture; std::uint8_t Draw_Text[0xc8];
 std::uint64_t Values[4];
};
static_assert(sizeof(Checkbox_TV)==0x218);
static_assert(offsetof(Checkbox_TV,Id)==8);
static_assert(offsetof(Checkbox_TV,Name)==0x10);
static_assert(offsetof(Checkbox_TV,Kind)==0x30);
static_assert(offsetof(Checkbox_TV,Rect)==0x34);
static_assert(offsetof(Checkbox_TV,X)==0x44);
static_assert(offsetof(Checkbox_TV,Y)==0x48);
static_assert(offsetof(Checkbox_TV,Width)==0x4c);
static_assert(offsetof(Checkbox_TV,Height)==0x50);
static_assert(offsetof(Checkbox_TV,Text)==0x58);
static_assert(offsetof(Checkbox_TV,Visible)==0x79);
static_assert(offsetof(Checkbox_TV,Checked)==0x98);
static_assert(offsetof(Checkbox_TV,Texture)==0xa0);
static_assert(offsetof(Checkbox_TV,Draw_Text)==0x130);
static_assert(offsetof(Checkbox_TV,Values)==0x1f8);
}
namespace leaf {
void* Clone_Checkbox_TV(void* self){return engine::ui::Clone_Checkbox(self);}
REIMPL_REPLACE(0x1401f0a00,leaf::Clone_Checkbox_TV);
}

namespace {
struct AI_Owner_TV { std::uint8_t pad0[0x30]; void* Definition; game_stl::Vector<void*> Managers; std::uint8_t pad50[8]; std::uint32_t State; };
static_assert(offsetof(AI_Owner_TV,Definition)==0x30);
static_assert(offsetof(AI_Owner_TV,Managers)==0x38);
static_assert(offsetof(AI_Owner_TV,State)==0x58);
struct Story_Text_TV { std::uint8_t pad0[0x10]; game_stl::String Name; game_stl::Vector<game_stl::WString> Text; std::uint32_t Value_A,Value_B; };
static_assert(offsetof(Story_Text_TV,Name)==0x10);
static_assert(offsetof(Story_Text_TV,Text)==0x30);
static_assert(offsetof(Story_Text_TV,Value_A)==0x48);
static_assert(offsetof(Story_Text_TV,Value_B)==0x4c);
}
namespace leaf {
std::uint32_t Load_Tactical_AI_Owner_TV(void* self,void* input,std::uint8_t flag) {
 auto* owner=static_cast<AI_Owner_TV*>(self); auto* reader=static_cast<ChunkReaderClass*>(input);
 std::uint8_t ok=1;
 while(reader->Open_Chunk()) {
  auto id=reader->Cur_Chunk_Id();
  if(id==0) {
   game_stl::String name{}; game_stl::Construct_Empty(&name); std::uint8_t inner=1;
   while(reader->Open_Micro_Chunk()) {
    switch(reader->Cur_Micro_Chunk_Id()) {
     case 0: reader->Read_String(reinterpret_cast<std::string*>(&name),nullptr); break;
     case 1: { std::uint64_t saved=0; inner &= static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr)); foundation::register_saved_identity(saved,reinterpret_cast<std::uint64_t>(self)); break; }
     case 2: reader->Read(&owner->State,4,nullptr); break;
    }
    reader->Close_Micro_Chunk();
   }
   void* system=engine::ai::Get_Personality_Manager();
   owner->Definition=reinterpret_cast<void*>(reinterpret_cast<std::uint64_t>(engine::ai::Find_Personality(system,&name)));
   game_stl::Tidy(&name); ok &= inner;
  } else if(id==1) {
   void* manager=reimpl::original<void*(*)(void*)>(0x1405f5110)(self);
   if(!manager)ok=0;
   else {
    ok &= static_cast<std::uint8_t>(TacticalAIManager_Load_OA(manager,input,flag));
    if(!ok) {
     // signature from call site 0x1404b07d9: rcx object and edx deleting flag 1; slot 0.
     using Destroy=void*(*)(void*,std::uint32_t); (*static_cast<Destroy**>(manager))[0](manager,1);
    } else if(owner->Managers.Last==owner->Managers.End)Insert_Qword_SV(&owner->Managers,owner->Managers.Last,&manager);
    else { *owner->Managers.Last=manager; ++owner->Managers.Last; }
   }
  }
  reader->Close_Chunk();
 }
 return ok;
}
REIMPL_REPLACE(0x1404b0750,leaf::Load_Tactical_AI_Owner_TV);
std::uint32_t Load_Story_Text_TV(void* self,void* input) {
 auto* owner=static_cast<Story_Text_TV*>(self); auto* reader=static_cast<ChunkReaderClass*>(input);
 std::uint8_t ok=1; std::uint32_t unused=0;
 game_stl::WString text{}; text.Capacity=7;
 auto* begin=owner->Text.First; auto* end=owner->Text.Last;
 if(end-begin) { for(auto* p=begin;p!=end;++p)game_stl::Tidy(p); owner->Text.Last=begin; }
 while(reader->Open_Micro_Chunk()) {
  text.Size=0; (text.Capacity>=8?text.Pointer:text.Buffer)[0]=0;
  // Switch table at 0x1404e64c8 verified against its six image-relative targets.
  switch(reader->Cur_Micro_Chunk_Id()) {
   case 0: reader->Read(&owner->Value_A,4,nullptr); break;
   case 1: reader->Read(&owner->Value_B,4,nullptr); break;
   case 2: reader->Read_String(reinterpret_cast<std::string*>(&owner->Name),nullptr); break;
   case 3: reader->Read(&unused,4,nullptr); break;
   case 4: reader->Read_WString(reinterpret_cast<std::wstring*>(&text),nullptr); break;
   case 5: { std::uint64_t saved=0; ok &= static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr)); foundation::register_saved_identity(saved,reinterpret_cast<std::uint64_t>(self)); break; }
  }
  if(text.Size) {
   auto* target=owner->Text.Last;
   if(target==owner->Text.End)Insert_Wide_String_TC(&owner->Text,target,&text);
   else {
    *reinterpret_cast<std::uint64_t*>(target->Buffer)=0; target->Size=0;target->Capacity=0;
    auto size=text.Size;auto* source=text.c_str();std::uint64_t capacity;
    if(size<8) {std::memcpy(target->Buffer,source,16);capacity=7;}
    else {
     capacity=size|7; if(capacity>0x7ffffffffffffffeULL)capacity=0x7ffffffffffffffeULL;
     target->Pointer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(target,capacity+1));
     std::memmove(target->Pointer,source,size*2+2);
    }
    target->Size=size;target->Capacity=capacity; ++owner->Text.Last;
   }
  }
  reader->Close_Micro_Chunk();
 }
 if(text.Capacity>=8)game_stl::Deallocate_Bytes(text.Pointer,text.Capacity*2+2);
 return ok;
}
REIMPL_REPLACE(0x1404e6230,leaf::Load_Story_Text_TV);
}

namespace {
struct Goal_Label_Manager_TV { std::uint8_t pad0[0xd8]; std::uint8_t Goal_Map; };
static_assert(offsetof(Goal_Label_Manager_TV,Goal_Map)==0xd8);
struct Goal_Label_TV { std::uint8_t pad0[8]; Goal_Label_Manager_TV* Manager; std::int32_t Id; };
static_assert(offsetof(Goal_Label_TV,Manager)==8);
static_assert(offsetof(Goal_Label_TV,Id)==0x10);
}
namespace leaf {
void* Format_Goal_Label_TV(void* self,void* output) {
 auto* label=static_cast<Goal_Label_TV*>(self); char buffer[32];
 auto count=static_cast<std::uint32_t>(Find_Key_Vector_Size_KN(&label->Manager->Goal_Map,label->Id));
 Format_Narrow_Unbounded_Flagged_IY(buffer,"(%d)",count);
 game_stl::String name;
 void* service=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Goal_Category));
 // signature from call site 0x1406c9e4f: rcx service, rdx 0x20-byte string out, r8d id; slot 5.
 using Name=void(*)(void*,game_stl::String*,std::int32_t);
 (*static_cast<Name**>(service))[5](service,&name,label->Id);
 game_stl::String suffix{}; game_stl::Construct_Empty(&suffix);
 Assign_String_TA(&suffix,buffer,std::strlen(buffer));
 game_stl::String prefix{}; prefix.Capacity=15;prefix.Size=6;
 std::memcpy(prefix.Buffer," Goals",6);prefix.Buffer[6]=0;
 if(name.Size<10) {
  prefix.Size=name.Size+6;
  // Distinct stack strings cannot alias; preserve the original three memmoves.
  std::memmove(prefix.Buffer+name.Size,prefix.Buffer,7);
  std::memmove(prefix.Buffer,name.c_str(),name.Size);
  std::memmove(prefix.Buffer+name.Size,name.c_str()+name.Size,0);
 } else Grow_Insert_String_ST(&prefix,name.Size,0,0,name.c_str(),name.Size);
 game_stl::String moved=prefix;
 prefix.Size=0; prefix.Capacity=15;prefix.Buffer[0]=0;
 // The uninitialized home byte in rdx at 0x1406c9f6a is unused by 0x140058010.
 Concatenate_Moved_Strings_SV(output,0,&moved,&suffix);
 game_stl::Tidy(&moved);game_stl::Tidy(&prefix);
 if(suffix.Capacity>=16)game_stl::Deallocate_Bytes(suffix.Pointer,suffix.Capacity+1);
 if(name.Capacity>=16)game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
 return output;
}
REIMPL_REPLACE(0x1406c9df0,leaf::Format_Goal_Label_TV);
}

namespace {
struct Named_Entry_TV { std::uint64_t Key; game_stl::String Name; std::uint64_t Value; };
static_assert(sizeof(Named_Entry_TV)==0x30);
struct Pending_Names_TV { std::uint8_t pad0[0x78]; std::uint8_t Map[0x40]; game_stl::Vector<Named_Entry_TV> Pending; };
static_assert(offsetof(Pending_Names_TV,Map)==0x78);
static_assert(offsetof(Pending_Names_TV,Pending)==0xb8);
struct Named_Player_TV { std::uint8_t pad0[0x4c]; std::int32_t Id; std::uint8_t pad50[0x428]; std::int32_t Name_Id; };
static_assert(offsetof(Named_Player_TV,Id)==0x4c);
static_assert(offsetof(Named_Player_TV,Name_Id)==0x478);
}
namespace leaf {
void Apply_Pending_Player_Names_TV(void* self) {
 auto* owner=static_cast<Pending_Names_TV*>(self);
 reimpl::original<void(*)(void*)>(0x1404e08e0)(owner->Map);
 std::uint32_t i=0;
 if(owner->Pending.Last-owner->Pending.First) do {
  std::uint64_t output[4]; Insert_Composite_Copy_QC(owner->Map,output,owner->Pending.First+i);++i;
 }while(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(owner->Pending.Last-owner->Pending.First));
 auto* first=owner->Pending.First;auto* last=owner->Pending.Last;
 if(first!=last) { for(auto* p=first;p!=last;++p)foundation::Destroy_Value_String8(p);first=owner->Pending.First; }
 owner->Pending.Last=first;
 auto count=static_cast<std::int32_t>((*::players::Primary_Field<std::intptr_t, 0x8>()-*::players::Primary_Field<std::intptr_t>())>>3);
 for(std::int32_t index=0;index<count;++index) {
  auto* player=::players::Native_Index_Lookup<Named_Player_TV*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),index);
  if(player && player->Name_Id==-1) {
   game_stl::String name;leaf::Format_Player_Name_UA(&name,player);
   std::int32_t id=-1;void* service=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
   // signature from call site 0x1404dfae6: rcx service, rdx string, r8 out int; AL tested, slot 4.
   using Resolve=bool(*)(void*,game_stl::String*,std::int32_t*);
   if((*static_cast<Resolve**>(service))[4](service,&name,&id))player->Name_Id=id;
   if(name.Capacity>=16)game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
  }
 }
}
REIMPL_REPLACE(0x1404df960,leaf::Apply_Pending_Player_Names_TV);
}

namespace {
struct Transform_TV { float M[3][4]; };
static_assert(sizeof(Transform_TV)==0x30);
}
namespace leaf {
void Apply_Ground_Transform_TV(void*,const float* position,const float* angles,void* renderable,const void* type) {
 float point[3]={position[0],position[1],position[2]}; float yaw=angles[2],pitch=angles[1],roll=angles[0];
 float height=0,slope_a=0,slope_b=0;
 if(Compute_Ground_Height_And_Slopes_TO(point,&height,&slope_a,&slope_b,yaw,type)) {point[2]=height;pitch=slope_a;roll=slope_b;}
 auto* matrix=reimpl::at<Transform_TV>(0x140b2ee08);
 matrix->M[0][0]=1;matrix->M[0][1]=0;matrix->M[0][2]=0;matrix->M[0][3]=point[0];
 matrix->M[1][0]=0;matrix->M[1][1]=1;matrix->M[1][2]=0;matrix->M[1][3]=point[1];
 matrix->M[2][0]=0;matrix->M[2][1]=0;matrix->M[2][2]=1;matrix->M[2][3]=point[2];
 // RIP constants 0x1408007dc (pi), 0x1408007d4 (2), 0x1408007f4 (360), 0x1408007ec (90).
 constexpr float radians=(3.1415927410125732f*2.0f)/360.0f;
 Rotate_Matrix_Z_BP(matrix,radians*yaw);
 float angle=radians*pitch;
 auto large=[](float x) {return (std::bit_cast<std::uint32_t>(x)&0x7f800000U)>0x1d000000U;};
 float sine=large(angle)?foundation::Sine(angle):angle;
 float cosine=large(angle)?foundation::Cosine(angle):1.0f;
 for(auto& row:matrix->M) {float first=cosine*row[0]-row[2]*sine;float third=cosine*row[2]+row[0]*sine;row[0]=first;row[2]=third;}
 angle=radians*roll;
 sine=large(angle)?foundation::Sine(angle):angle;
 cosine=large(angle)?foundation::Cosine(angle):1.0f;
 for(auto& row:matrix->M) {float second=cosine*row[1]+sine*row[2];float third=cosine*row[2]-row[1]*sine;row[1]=second;row[2]=third;}
 Rotate_Matrix_Z_BP(matrix,radians*90.0f);
 // signature from call site 0x1403c13c5: rcx renderable, rdx matrix; return ignored, slot 5.
 using Set=void(*)(void*,Transform_TV*);(*static_cast<Set**>(renderable))[5](renderable,matrix);
}
REIMPL_REPLACE(0x1403c0fb0,leaf::Apply_Ground_Transform_TV);
}

namespace {
struct Budget_Goal_TV { std::uint8_t Base[0x48]; std::uint64_t Value; };
static_assert(sizeof(Budget_Goal_TV)==0x50);
static_assert(offsetof(Budget_Goal_TV,Value)==0x48);
struct Budget_TV { std::uint8_t pad0[0x30]; void* Function; std::uint32_t Values[11]; std::uint8_t pad64[4]; game_stl::Vector<std::uint64_t> Goals; };
static_assert(offsetof(Budget_TV,Function)==0x30);
static_assert(offsetof(Budget_TV,Values)==0x38);
static_assert(offsetof(Budget_TV,Goals)==0x68);
}
namespace leaf {
std::uint32_t Load_AI_Budget_TV(void* self,void* input) {
 auto* owner=static_cast<Budget_TV*>(self);auto* reader=static_cast<ChunkReaderClass*>(input);
 std::uint8_t ok=reader->Open_Chunk(); game_stl::String name{};game_stl::Construct_Empty(&name);
 while(reader->Open_Micro_Chunk()) {
  auto id=reader->Cur_Micro_Chunk_Id();
  // Jump table 0x140614178: micro IDs 0x12..0x1c, checked against all eleven targets.
  switch(id) {
   case 0x12:reader->Read_String(reinterpret_cast<std::string*>(&name),nullptr);break;
   case 0x13:reader->Read(&owner->Values[1],4,nullptr);break;
   case 0x14:reader->Read(&owner->Values[3],4,nullptr);break;
   case 0x15:reader->Read(&owner->Values[4],4,nullptr);break;
   case 0x16:reader->Read(&owner->Values[7],4,nullptr);break;
   case 0x17:reader->Read(&owner->Values[8],4,nullptr);break;
   case 0x18:reader->Read(&owner->Values[5],4,nullptr);break;
   case 0x19:reader->Read(&owner->Values[6],4,nullptr);break;
   case 0x1a:reader->Read(&owner->Values[9],4,nullptr);break;
   case 0x1b:reader->Read(&owner->Values[10],4,nullptr);break;
   case 0x1c:reader->Read(&owner->Values[0],4,nullptr);break;
   default:ok=0;break;
  }
  reader->Close_Micro_Chunk();
 }
 ok &= static_cast<std::uint8_t>(reader->Close_Chunk());
 // IAT 0x1407fd688: ThePerceptionFunctionManagerPtr; 0x1407fd658: Get_Managed_Object.
 auto* manager=engine::ai::Perception_Manager_Slot();
 using Lookup=void*(*)(void*,const game_stl::String*);
 owner->Function=engine::ai::Get_Perception_Function(manager,&name);
 ok &= static_cast<std::uint8_t>(reader->Open_Chunk());
 while(reader->Open_Chunk()) {
  auto id=reader->Cur_Chunk_Id();auto index=static_cast<std::uint32_t>(owner->Goals.size());
  if(id!=0x1e)ok=0;
  auto* goal=static_cast<Budget_Goal_TV*>(game_stl::Game_New(0x50));
  if(goal) {Construct_AIDiagnostics_Object21(goal);engine::ai::Install_Budget_Goal_Table(goal);goal->Value=0;}
  std::uint64_t pointer=reinterpret_cast<std::uint64_t>(goal);
  if(owner->Goals.Last==owner->Goals.End)Insert_Qword_Vector_TB(&owner->Goals,owner->Goals.Last,&pointer);
  else {*owner->Goals.Last=pointer;++owner->Goals.Last;}
  ok &= static_cast<std::uint8_t>(Read_Budget_Goal_MN(reinterpret_cast<void*>(owner->Goals.First[index]),input));
  reader->Close_Chunk();
 }
 ok &= static_cast<std::uint8_t>(reader->Close_Chunk());
 if(name.Capacity>=16)game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
 return ok;
}
REIMPL_REPLACE(0x140613e90,leaf::Load_AI_Budget_TV);
}

#include "game/foundation/reference_fixups.hpp"
#include "game/leaf/leaf_lo/leaf_api_lo.hpp"
namespace {
// MultiLinkedListClass<PerceptionGridEntryClass>, vtable RTTI 0x1408b4498.
struct Grid_List_TV { void* Vtable; void* Next; void* Previous; std::uint64_t A,B,C; std::uint32_t Count,Enabled,Tag,Padding; std::uint64_t Tail; };
static_assert(sizeof(Grid_List_TV)==0x48);
static_assert(offsetof(Grid_List_TV,Next)==8);
static_assert(offsetof(Grid_List_TV,Previous)==0x10);
static_assert(offsetof(Grid_List_TV,A)==0x18);
static_assert(offsetof(Grid_List_TV,B)==0x20);
static_assert(offsetof(Grid_List_TV,C)==0x28);
static_assert(offsetof(Grid_List_TV,Count)==0x30);
static_assert(offsetof(Grid_List_TV,Enabled)==0x34);
static_assert(offsetof(Grid_List_TV,Tag)==0x38);
static_assert(offsetof(Grid_List_TV,Tail)==0x40);
struct Grid_Fixup_TV { game_stl::Vector<std::uint64_t> Values; void* List; };
static_assert(offsetof(Grid_Fixup_TV,List)==0x18);
}
namespace leaf {
std::uint32_t Load_Perception_Grid_List_TV(void* input,void** list) {
 auto* reader=static_cast<ChunkReaderClass*>(input); Grid_Fixup_TV* fixup=nullptr;
 std::int32_t count=0,index=0;std::uint8_t ok=1;
 while(reader->Open_Micro_Chunk()) {
  switch(reader->Cur_Micro_Chunk_Id()) {
   case 5: {
    std::uint64_t saved=0;ok &= static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));
    foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(fixup->Values.First+index),saved,0,0);++index;break;
   }
   case 6: {
    ok &= static_cast<std::uint8_t>(reader->Read(&count,4,nullptr));
    auto* current=*list;
    if(!current) {
     *list=engine::modes::New_Perception_List(engine::modes::Perception_List_Kind::Entries);
    } else while(List_Front_Value_Or_Null_LO_Entry(current)) {void* output[2];Take_First_Membership(current,output);}
    fixup=static_cast<Grid_Fixup_TV*>(game_stl::Game_New(0x20));
    if(fixup) {fixup->List=nullptr;fixup->Values={};}
    fixup->List=*list;
    foundation::enqueue_completion_callback(reinterpret_cast<void*>(reimpl::original<void(*)(void*)>(0x14053b380)),fixup);
    auto size=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));auto old=fixup->Values.size();
    if(size<old)fixup->Values.Last=fixup->Values.First+size;
    else if(size>old) {
     if(size<=static_cast<std::uint64_t>(fixup->Values.End-fixup->Values.First)) {
      std::memset(fixup->Values.Last,0,(size-old)*8);fixup->Values.Last+=size-old;
     } else Grow_Zero_Qwords_SW(&fixup->Values,size);
    }
    break;
   }
  }
  reader->Close_Micro_Chunk();
 }
 return ok;
}
REIMPL_REPLACE(0x1406523f0,leaf::Load_Perception_Grid_List_TV);
}

#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/core/debug.hpp"
namespace {
struct Reward_Player_TV { std::uint8_t pad0[0x68];void* Faction;std::uint8_t pad70[0x14];std::uint32_t Tech_Level; };
static_assert(offsetof(Reward_Player_TV,Faction)==0x68);
static_assert(offsetof(Reward_Player_TV,Tech_Level)==0x84);
struct Reward_Context_TV {std::uint8_t pad0[0x638];Reward_Player_TV* Player;};
static_assert(offsetof(Reward_Context_TV,Player)==0x638);
struct Reward_TV {std::uint8_t pad0[0x50];game_stl::String Unlock,Lock;std::uint8_t pad90[0x198];Reward_Context_TV* Context;};
static_assert(offsetof(Reward_TV,Unlock)==0x50);
static_assert(offsetof(Reward_TV,Lock)==0x70);
static_assert(offsetof(Reward_TV,Context)==0x228);
struct Reward_Type_TV {std::uint8_t pad0[0xc1];std::uint8_t Buildable,Required;std::uint8_t padc3[0x7d9];std::uint32_t Tech_Level;};
static_assert(offsetof(Reward_Type_TV,Buildable)==0xc1);
static_assert(offsetof(Reward_Type_TV,Required)==0xc2);
static_assert(offsetof(Reward_Type_TV,Tech_Level)==0x89c);
}
namespace leaf {
void Apply_Story_Unit_Unlock_TV(void* self) {
 auto* reward=static_cast<Reward_TV*>(self);auto* player=reward->Context->Player;auto* registry=foundation::Type_Directory_Field<void,0x0>();
 if(reward->Unlock.Size)if(auto* type=Find_Name_Record_BX(registry,reward->Unlock.c_str())) {
  reimpl::original<bool(*)(void*,void*)>(0x140286100)(player,type);Add_Unique_Owner_Entry_BZ(player,type);
  Debug_Printf("STORY REWARD - Unlocking unit %s\015\012",reward->Unlock.c_str());
 }
 if(reward->Lock.Size)if(auto* type=Find_Name_Record_BX(registry,reward->Lock.c_str())) {
  Add_Unique_Pointer_1c0_CB(player,type);Debug_Printf("STORY REWARD - Locking unit %s\015\012",reward->Lock.c_str());
 }
 auto* faction=player->Faction;
 if(faction) {Current_Pointer(::players::Primary_Field<void>());faction=player->Faction;}
 auto* source=engine::config::Game_Constants_Field<game_stl::String,0x12e0>();game_stl::String name{};game_stl::Construct_Empty(&name);
 Assign_String_TA(&name,source->c_str(),std::strlen(source->c_str()));
 auto* match=Find_Named_Element_Entry((&engine::factions::Primary()),&name);
 if(name.Capacity>=16)game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
 if(match==faction) {
  auto level=player->Tech_Level;auto count=foundation::Type_Directory_Count(registry);
  for(std::int32_t i=0;i<count;++i) {
   auto* type=foundation::Type_Directory_Element_As<Reward_Type_TV>(registry,i);
   if(List_Contains_Pointer(type,faction)&&type->Tech_Level<=level&&type->Buildable&&
      statics::Contains_Pointer<0x1b0,0x1b8>(player,type)!=1&&type->Required)return;
  }
  Advance_84_If_Below_88_Entry(player);
 }
}
REIMPL_REPLACE(0x14045e8b0,leaf::Apply_Story_Unit_Unlock_TV);
}

#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
namespace {
struct Language_Record_TV {game_stl::WString Text;std::uint32_t Color_A[4],Color_B[4];std::uint32_t Value;std::uint32_t Padding;void* Object;};
static_assert(sizeof(Language_Record_TV)==0x50);
static_assert(offsetof(Language_Record_TV,Color_A)==0x20);
static_assert(offsetof(Language_Record_TV,Color_B)==0x30);
static_assert(offsetof(Language_Record_TV,Value)==0x40);
static_assert(offsetof(Language_Record_TV,Object)==0x48);
game_stl::String Language_List_Key_TV() {
 game_stl::String key;key.Pointer=static_cast<char*>(game_stl::Game_New(0x20));key.Size=0x11;key.Capacity=0x1f;
 std::memcpy(key.Pointer,"IDC_LANGUAGE_LIST",0x11);key.Pointer[0x11]=0;return key;
}
}
namespace leaf {
void Populate_Wrapped_Dialog_Text_TV(const char* key,const std::wstring* text,void* style) {
 game_stl::Vector<game_stl::WString> lines{};game_stl::String name;
 auto make=[&]() {game_stl::Construct_Empty(&name);Assign_String_TA(&name,key,std::strlen(key));};
 auto* gui=engine::ui::Primary_GUI_Field<void,0>();auto dialog=[](){return engine::ui::Planet_Information().Dialog;};
 make();engine::ui::Clear_Named_Listbox_Rows(gui,dialog(),&name,0);game_stl::Tidy(&name);
 make();Wrap_Gadget_Text_By_Name_BS(gui,dialog(),reinterpret_cast<std::string*>(&name),text,reinterpret_cast<std::vector<std::wstring>*>(&lines));game_stl::Tidy(&name);
 std::uint32_t index=0;
 if(lines.size())do {
  make();Dispatch_Named_Dialog_Entry_Thunk(gui,dialog(),reinterpret_cast<std::string*>(&name),lines.First+index,index,style,style,0,0,1,0);game_stl::Tidy(&name);++index;
 }while(index<lines.size());
 make();engine::ui::Reset_Named_Listbox_Scroll(gui,dialog(),&name);game_stl::Tidy(&name);
 make();engine::ui::Refresh_Named_Listbox(gui,dialog(),&name);game_stl::Tidy(&name);
 if(lines.First) {for(auto* p=lines.First;p!=lines.Last;++p)game_stl::Tidy(p);game_stl::Free_Storage(&lines);}
}
REIMPL_REPLACE(0x1400d5d00,leaf::Populate_Wrapped_Dialog_Text_TV);
void Populate_Language_List_TV() {
 auto* gui=engine::ui::Primary_GUI_Field<void,0>();auto dialog=[](){return *reimpl::at<std::int32_t>(0x140a12238);};
 auto key=Language_List_Key_TV();engine::ui::Clear_Named_Listbox_Rows(gui,dialog(),&key,0);game_stl::Tidy(&key);
 auto* names=reimpl::at<game_stl::WString>(0x140a14030);
 for(std::int32_t i=0;i<11;++i) {
  game_stl::Vector<Language_Record_TV> records{};Language_Record_TV record;
  engine::ui::Construct_Listbox_Column(&record);
  Assign_Wide_Text_TC(&record.Text,names[i].c_str(),names[i].Size);record.Value=0;
  if(i==*reimpl::at<std::int32_t>(0x140a625f4)) {
   std::memcpy(record.Color_B,engine::graphics::Palette_Color(10),16);
   std::memcpy(record.Color_A,engine::graphics::Palette_Color(10),16);
  }
  if(records.Last==records.End)Insert_Record80_SU(&records,records.Last,&record);
  else {engine::ui::Copy_Listbox_Column(records.Last,&record);++records.Last;}
  key=Language_List_Key_TV();
  engine::ui::Add_Named_Listbox_Row(gui,dialog(),&key,&records,static_cast<std::uint32_t>(i),0,0,0,nullptr);
  game_stl::Tidy(&key);engine::ui::Destroy_Listbox_Column(&record);
  if(records.First) {for(auto* p=records.First;p!=records.Last;++p)engine::ui::Destroy_Listbox_Column(p);game_stl::Free_Storage(&records);}
 }
 key=Language_List_Key_TV();engine::ui::Refresh_Named_Listbox(gui,dialog(),&key);game_stl::Tidy(&key);
}
REIMPL_REPLACE(0x1401215a0,leaf::Populate_Language_List_TV);
}

#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
namespace {
struct Texture_Rect_TV {std::uint8_t Base[0x48];std::uint32_t Value;std::uint8_t pad4c[4];game_stl::String Name;std::uint8_t Flag;std::uint8_t pad71[7];void* Reference;std::uint32_t Values[4];};
static_assert(sizeof(Texture_Rect_TV)==0x90);
static_assert(offsetof(Texture_Rect_TV,Value)==0x48);
static_assert(offsetof(Texture_Rect_TV,Name)==0x50);
static_assert(offsetof(Texture_Rect_TV,Flag)==0x70);
static_assert(offsetof(Texture_Rect_TV,Reference)==0x78);
static_assert(offsetof(Texture_Rect_TV,Values)==0x80);
struct Gadget_Parent_TV {std::uint8_t pad0[0xb8];float X,Y;};
static_assert(offsetof(Gadget_Parent_TV,X)==0xb8);
static_assert(offsetof(Gadget_Parent_TV,Y)==0xbc);
struct Image_Gadget_TV {
 std::uint8_t pad0[0x10];game_stl::String Name;std::uint8_t pad30[0xc];std::int32_t Pixel_Width,Pixel_Height;float X,Y,Width,Height;
 std::uint8_t pad54[0x25];std::uint8_t Enabled;std::uint8_t pad7a[6];Gadget_Parent_TV* Parent;
 std::uint8_t pad88[0x10];std::uint8_t Selected;std::uint8_t pad99[7];Texture_Rect_TV Rect;
 std::uint8_t pad130[0xc8];std::uint32_t Selected_Rect[4],Normal_Rect[4];
};
static_assert(offsetof(Image_Gadget_TV,Name)==0x10);
static_assert(offsetof(Image_Gadget_TV,Pixel_Width)==0x3c);
static_assert(offsetof(Image_Gadget_TV,Pixel_Height)==0x40);
static_assert(offsetof(Image_Gadget_TV,X)==0x44);
static_assert(offsetof(Image_Gadget_TV,Y)==0x48);
static_assert(offsetof(Image_Gadget_TV,Width)==0x4c);
static_assert(offsetof(Image_Gadget_TV,Height)==0x50);
static_assert(offsetof(Image_Gadget_TV,Enabled)==0x79);
static_assert(offsetof(Image_Gadget_TV,Parent)==0x80);
static_assert(offsetof(Image_Gadget_TV,Selected)==0x98);
static_assert(offsetof(Image_Gadget_TV,Rect)==0xa0);
static_assert(offsetof(Image_Gadget_TV,Selected_Rect)==0x1f8);
static_assert(offsetof(Image_Gadget_TV,Normal_Rect)==0x208);
}
namespace leaf {
void Refresh_Image_Gadget_TV(void* self){engine::ui::Rebuild_Checkbox(self);}
REIMPL_REPLACE(0x1401f06f0,leaf::Refresh_Image_Gadget_TV);
}

#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
namespace {
struct Build_Record_TV {void* Type;std::uint64_t Reference;std::uint8_t Flag;std::uint8_t Padding[7];};
static_assert(sizeof(Build_Record_TV)==0x18);
static_assert(offsetof(Build_Record_TV,Type)==0);
static_assert(offsetof(Build_Record_TV,Reference)==8);
static_assert(offsetof(Build_Record_TV,Flag)==0x10);
struct Build_Reference_TV {std::uint8_t pad0[0x30];void* Interface;};
static_assert(offsetof(Build_Reference_TV,Interface)==0x30);
struct Build_State_TV {std::uint8_t pad0[0x10];void* Tasks;Build_Reference_TV* Object;std::uint32_t Value;std::uint32_t Padding;std::uint64_t Reference;std::uint32_t Counter;std::uint32_t Padding34;game_stl::Vector<Build_Record_TV> Records;std::uint32_t A,B;};
static_assert(offsetof(Build_State_TV,Tasks)==0x10);
static_assert(offsetof(Build_State_TV,Object)==0x18);
static_assert(offsetof(Build_State_TV,Value)==0x20);
static_assert(offsetof(Build_State_TV,Reference)==0x28);
static_assert(offsetof(Build_State_TV,Counter)==0x30);
static_assert(offsetof(Build_State_TV,Records)==0x38);
static_assert(offsetof(Build_State_TV,A)==0x50);
static_assert(offsetof(Build_State_TV,B)==0x54);
}
namespace leaf {
std::uint32_t Load_Build_State_TV(void* self,void* input) {
 auto* state=static_cast<Build_State_TV*>(self);auto* reader=static_cast<ChunkReaderClass*>(input);
 std::int32_t count=0;std::int64_t index=-1;std::uint8_t ok=1;
 while(reader->Open_Chunk()) {
  switch(reader->Cur_Chunk_Id()) {
   case 0:
    while(reader->Open_Micro_Chunk()) {
     // Jump table 0x14053c34c decoded for micro IDs 2..16.
     switch(reader->Cur_Micro_Chunk_Id()) {
      case 2: {
       if(state->Object) {
        auto* object=&state->Object->Interface;
        // signature from call site 0x14053c119: rcx reference subobject, slot 1; return ignored.
        using Release=void(*)(void*);(*reinterpret_cast<Release**>(object))[1](object);state->Object=nullptr;
       }
       auto read=static_cast<std::uint8_t>(reader->Read(&state->Object,8,nullptr));
       if(state->Object)Add_Unique_Reference_Notification_BV(reinterpret_cast<std::uint64_t>(&state->Object),0x40,reinterpret_cast<std::uint64_t>(state->Object),0,0);
       ok &= read&1;break;
      }
      case 3:ok &= static_cast<std::uint8_t>(reader->Read(&state->Reference,8,nullptr));if(state->Reference)foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&state->Reference),state->Reference,0,0);break;
      case 4:reader->Read(&state->Value,4,nullptr);break;
      case 5:reader->Read(&state->Counter,4,nullptr);break;
      case 6:reader->Read(&engine::production::Next_Queue_Request_ID(),4,nullptr);break;
      case 7:case 8: {std::uint64_t saved=0;ok &= static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));foundation::register_saved_identity(saved,reinterpret_cast<std::uint64_t>(self));break;}
      case 14:reader->Read(&count,4,nullptr);break;
      case 15:reader->Read(&state->A,4,nullptr);break;
      case 16:reader->Read(&state->B,4,nullptr);break;
     }
     reader->Close_Micro_Chunk();
    }
    break;
   case 1:ok &= static_cast<std::uint8_t>(Load_Build_Task_List_TQ(input,&state->Tasks));break;
   case 10: {
    auto* record=state->Records.First+index;++index;std::uint8_t record_ok=1;
    while(reader->Open_Micro_Chunk()) {
     switch(reader->Cur_Micro_Chunk_Id()) {
      case 11: {std::int32_t id=-1;record_ok &= static_cast<std::uint8_t>(reader->Read(&id,4,nullptr));record->Type=id?Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),static_cast<std::uint32_t>(id)):nullptr;break;}
      case 12:record_ok &= static_cast<std::uint8_t>(reader->Read(&record->Reference,8,nullptr));if(record->Reference)foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&record->Reference),record->Reference,0,0);break;
      case 13:reader->Read(&record->Flag,1,nullptr);break;
     }
     reader->Close_Micro_Chunk();
    }
    ok &= record_ok;break;
   }
  }
  if(count) {
   auto size=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));auto old=state->Records.size();
   if(size<old)state->Records.Last=state->Records.First+size;
   else if(size>old) {
    if(size>static_cast<std::uint64_t>(state->Records.End-state->Records.First))Grow_Zero_Records24_SZ(&state->Records,size);
    else {auto* end=state->Records.Last;for(auto n=size-old;n;--n,++end){end->Type=nullptr;end->Reference=0;end->Flag=0;}state->Records.Last=end;}
   }
   count=0;index=0;
  }
  reader->Close_Chunk();
 }
 return ok;
}
REIMPL_REPLACE(0x14053bf30,leaf::Load_Build_State_TV);
}

#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
namespace {
struct Weighted_Target_TV {void* Factory;float Weight;std::uint32_t Padding;void* Target;};
static_assert(sizeof(Weighted_Target_TV)==0x18);
static_assert(offsetof(Weighted_Target_TV,Weight)==8);
static_assert(offsetof(Weighted_Target_TV,Target)==0x10);
struct Active_Target_TV {void* Object;float Elapsed;std::uint32_t Id;};
static_assert(sizeof(Active_Target_TV)==0x10);
static_assert(offsetof(Active_Target_TV,Elapsed)==8);
static_assert(offsetof(Active_Target_TV,Id)==0xc);
struct Target_Factories_TV {std::uint8_t pad0[0x118];game_stl::Vector<void*> Factories;};
static_assert(offsetof(Target_Factories_TV,Factories)==0x118);
struct Target_Selector_TV {std::uint8_t pad0[0x10];Target_Factories_TV* Source;game_stl::Vector<Active_Target_TV> Active;game_stl::Vector<void*> Candidates;};
static_assert(offsetof(Target_Selector_TV,Source)==0x10);
static_assert(offsetof(Target_Selector_TV,Active)==0x18);
static_assert(offsetof(Target_Selector_TV,Candidates)==0x30);
}
namespace leaf {
std::uint32_t Select_Weighted_Target_TV(void* self,void* target) {
 auto* selector=static_cast<Target_Selector_TV*>(self);if(!target||!selector->Source)return 0;
 game_stl::Vector<Weighted_Target_TV> choices{};std::uint32_t result=0;
 auto* source=selector->Source;
 for(auto* p=source->Factories.First;p!=source->Factories.Last;++p)if(*p) {
  void* match=nullptr;float weight=Find_Best_Matching_Target_TM(*p,target,&selector->Candidates,&match);
  if(!(0.0f>=weight)) {
   Weighted_Target_TV choice;choice.Factory=*p;choice.Weight=weight;choice.Target=match;
   if(choices.Last==choices.End)Insert_Record24_TC(&choices,choices.Last,&choice);
   else {std::memcpy(choices.Last,&choice,sizeof(choice));++choices.Last;}
  }
 }
 if(choices.First!=choices.Last) {
  float total=0;for(auto* p=choices.First;p!=choices.Last;++p)total+=p->Weight;
  if(!(0.0f>=total)) {
   float random=leaf_h::Random_Float_Between(0,total);
   float selected=0.0f>random?0.0f:(total<random?total:random),accumulated=0;
   for(auto* p=choices.First;p!=choices.Last;++p) {
    accumulated+=p->Weight;if(!(accumulated>=selected))continue;
    // signature from call site 0x1406aafec: rcx factory; RAX object result, slot 4.
    using Create=void*(*)(void*);auto* object=(*static_cast<Create**>(p->Factory))[4](p->Factory);
    if(object) {
     game_stl::Vector<void*> candidates;Copy_Construct_Pointer_Vector_JL(&candidates,&selector->Candidates);
     auto* found=candidates.First;for(;found!=candidates.Last&&*found!=target;++found){}
     if(found!=candidates.Last) {std::memmove(found,found+1,static_cast<std::size_t>(candidates.Last-found-1)*8);--candidates.Last;}
     void* other=nullptr;
     if(p->Target) {
      found=candidates.First;for(;found!=candidates.Last&&*found!=p->Target;++found){}
      // Original unconditionally erases this match, including when absent.
      std::memmove(found,found+1,static_cast<std::size_t>(candidates.Last-found-1)*8);--candidates.Last;other=p->Target;
     }
     // signature from call site 0x1406ab08d: rcx object, rdx target, r8 optional match, r9 vector; AL tested, slot 5.
     using Initialize=bool(*)(void*,void*,void*,void*);
     if(!(*static_cast<Initialize**>(object))[5](object,target,other,&candidates)) {
      // signature from call site 0x1406ab09f: rcx object, edx deleting flag 1; slot 0.
      using Destroy=void*(*)(void*,std::uint32_t);(*static_cast<Destroy**>(object))[0](object,1);
     } else {
      Active_Target_TV active;active.Object=object;active.Elapsed=0;
      // signature from call site 0x1406ab0ae: rcx object; EAX id result, slot 6.
      using Id=std::uint32_t(*)(void*);active.Id=(*static_cast<Id**>(object))[6](object);
      if(selector->Active.Last==selector->Active.End)Insert_Words16_SW(&selector->Active,selector->Active.Last,&active);
      else {*selector->Active.Last=active;++selector->Active.Last;}result=1;
     }
     if(candidates.First)game_stl::Free_Storage(&candidates);
    }
    break;
   }
  }
 }
 if(choices.First)game_stl::Free_Storage(&choices);return result;
}
REIMPL_REPLACE(0x1406aae80,leaf::Select_Weighted_Target_TV);
}

#include "game/leaf/leaf_qx/leaf_api_qx.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/io/dynamic_vector.hpp"
namespace {
struct Selection_Mode_TV {void* Vtable;std::uint8_t pad8[0x10];void* Objects;std::uint8_t pad20[0x70];void* Query_Context;};
static_assert(offsetof(Selection_Mode_TV,Objects)==0x18);
static_assert(offsetof(Selection_Mode_TV,Query_Context)==0x90);
struct Selection_Object_TV {std::uint8_t pad0[0x298];void* Type;};
static_assert(offsetof(Selection_Object_TV,Type)==0x298);
struct Selection_Owner_TV {std::uint8_t pad0[0x40];DynamicVectorClass<void*> Selection;};
static_assert(offsetof(Selection_Owner_TV,Selection)==0x40);
}
namespace leaf {
bool Select_All_Of_Type_TV(void* self,void* type,std::uint8_t notify) {
 if(!type)return false;auto* owner=static_cast<Selection_Owner_TV*>(self);
 auto mode=[](){return *engine::modes::Manager_Field<Selection_Mode_TV*,0x38>();};
 // signature from call site 0x14003a6bb: rcx current mode, slot 32; RAX query interface.
 using Get=void*(*)(void*);void* query=(*reinterpret_cast<Get**>(mode()))[32](mode());
 float size[2]={1,1};std::uint64_t output=0;
 // signature from call site 0x14003a70a: rcx query, rdx out qword, r8 float pair, r9 mode context, stack callback; slot 14.
 using Query=DynamicVectorClass<void*>*(*)(void*,void*,float*,void*,void*);
 auto* results=(*static_cast<Query**>(query))[14](query,&output,size,mode()->Query_Context,reinterpret_cast<void*>(&leaf::Is_Lookup_Object_Enabled_RC));
 bool added=false;
 for(std::int32_t i=0;i<results->ActiveCount;++i) {
  auto* object=static_cast<Selection_Object_TV*>(Pick_Result_Object_QX(mode()->Objects,results->Vector[i],0,0));
  if(!object||object->Type!=type)continue;
  auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
  if(!reimpl::original<bool(*)(void*,void*,std::int32_t)>(0x14029c040)(mode()->Objects,object,player))continue;
  bool found=false;if(owner->Selection.Vector)for(std::int32_t j=0;j<owner->Selection.ActiveCount;++j)if(owner->Selection.Vector[j]==object){found=true;break;}
  if(found)continue;
  auto capacity=owner->Selection.VectorMax;
  if(owner->Selection.ActiveCount>=capacity)Resize_Pointer_Vector_BV(&owner->Selection,static_cast<std::uint32_t>(capacity+(capacity/10<10?10:capacity/10)),0,1);
  owner->Selection.Vector[owner->Selection.ActiveCount]=object;++owner->Selection.ActiveCount;added=true;
 }
 if(!added||owner->Selection.ActiveCount<=0)return false;
 auto* event=game_stl::Game_New(0x248);if(event)event=Construct_Select_Event_TA(event);
 Collect_Unique_Object_Ids(event,&owner->Selection);Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
 if(notify==1)reimpl::original<void(*)(void*)>(0x140044280)(self);return true;
}
REIMPL_REPLACE(0x14003a690,leaf::Select_All_Of_Type_TV);
}

#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_pl/leaf_api_pl.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
namespace {
struct Obstacle_Query_TV {float Radius_X,Radius_Y,Unit;std::uint32_t Zero;float Start_X,Start_Y,End_X,End_Y,Time_Start,Time_End;std::uint64_t Sentinel;std::uint64_t Ignored;std::uint32_t Layer,Padding;std::uint64_t Tail;};
static_assert(sizeof(Obstacle_Query_TV)==0x48);
static_assert(offsetof(Obstacle_Query_TV,Radius_X)==0);
static_assert(offsetof(Obstacle_Query_TV,Radius_Y)==4);
static_assert(offsetof(Obstacle_Query_TV,Unit)==8);
static_assert(offsetof(Obstacle_Query_TV,Zero)==0xc);
static_assert(offsetof(Obstacle_Query_TV,Start_X)==0x10);
static_assert(offsetof(Obstacle_Query_TV,Start_Y)==0x14);
static_assert(offsetof(Obstacle_Query_TV,End_X)==0x18);
static_assert(offsetof(Obstacle_Query_TV,End_Y)==0x1c);
static_assert(offsetof(Obstacle_Query_TV,Time_Start)==0x20);
static_assert(offsetof(Obstacle_Query_TV,Time_End)==0x24);
static_assert(offsetof(Obstacle_Query_TV,Ignored)==0x30);
static_assert(offsetof(Obstacle_Query_TV,Layer)==0x38);
struct Exclusion_Node_TV {Exclusion_Node_TV* Next;void* Previous;std::uint32_t Id;float X,Y,Z;};
static_assert(offsetof(Exclusion_Node_TV,Id)==0x10);
static_assert(offsetof(Exclusion_Node_TV,X)==0x14);
static_assert(offsetof(Exclusion_Node_TV,Y)==0x18);
static_assert(offsetof(Exclusion_Node_TV,Z)==0x1c);
struct Exclusions_TV {std::uint64_t Prefix;Exclusion_Node_TV* Head;};
static_assert(offsetof(Exclusions_TV,Head)==8);
}
namespace leaf {
float* Find_Line_Position_TV(void*,float* output,void* object,const float* center,const float* direction,std::uint32_t mask,std::uint64_t ignored,void* exclusions) {
 if(!object) {output[0]=center[0];output[1]=center[1];output[2]=center[2];return output;}
 auto radius=Radius_Plus_Angle_Term_KT_Entry(object);float quarter=radius*0.25f;
 // MAXSS chooses its second operand on unordered: constants 0x140819104=50, 0x1408054d0=.25.
 float step=50.0f>quarter?50.0f:quarter;float point[3]={center[0],center[1],center[2]};float dx=step*direction[0],dy=step*direction[1];
 Obstacle_Query_TV query;leaf_h::Init_Sentinel_Record(reinterpret_cast<leaf_h::SentinelRecord*>(&query));
 query.Unit=1;query.Zero=0;query.Radius_X=radius;query.Radius_Y=radius;query.Time_Start=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>());query.Time_End=4294967296.0f;
 query.Layer=static_cast<std::uint32_t>(static_cast<std::int32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),static_cast<std::uint8_t>(0))));query.Ignored=ignored;
 auto mode=[](){return *engine::modes::Manager_Field<Selection_Mode_TV*,0x38>();};
 auto* list=static_cast<Exclusions_TV*>(exclusions);
 for(std::uint32_t attempt=0;attempt<30;++attempt) {
  query.Start_X=point[0];query.Start_Y=point[1];query.End_X=point[0];query.End_Y=point[1];
  // signature from call site 0x1405d0f49: rcx mode; RAX obstacle service, slot 71.
  using Get=void*(*)(void*);void* service=(*reinterpret_cast<Get**>(mode()))[71](mode());std::uint32_t bits=0;
  if(service) {
   auto hit=leaf::Find_Element_By_Key_From_Source_38_Entry(service,&query);bits=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(hit));
   Obstacle_Query_TV second;leaf::Copy_Ellipse_Query_Record_T(&second,&query);
   second.Radius_Y+=*engine::config::Game_Constants_Field<float,0x1414>();second.Layer=8;
   hit=leaf::Find_Element_By_Key_From_Source_38_Entry(service,&second);bits|=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(hit));
  }
  if(!(mask&bits)) {
   engine::pathfinding::Get_Space_Pathfinder();
   if(Point_Inside_Mode_Bounds_NF(point,0)) {
    bool blocked=false;
    for(auto* node=list->Head->Next;node!=list->Head;node=node->Next) {
     float x=node->X,y=node->Y,z=node->Z;auto* other=collision::Find_Object_By_Id(mode()->Objects,node->Id);
     if(other) {
      float limit=Radius_Plus_Angle_Term_KT_Entry(other)+radius;x=point[0]-x;y=point[1]-y;z=point[2]-z;
      float distance=foundation::Square_Root((x*x+y*y)+z*z);
      if(limit>distance){blocked=true;break;}
     }
    }
    if(!blocked){output[0]=point[0];output[2]=point[2];output[1]=point[1];return output;}
   }
  }
  point[0]+=dx;point[1]+=dy;point[2]+=0.0f;
 }
 auto* finder=engine::pathfinding::Get_Space_Pathfinder();Find_Ring_Position_PL(finder,output,object,center,0,0,mask,ignored,exclusions);return output;
}
REIMPL_REPLACE(0x1405d0d90,leaf::Find_Line_Position_TV);
}

#include "game/leaf/leaf_ki/leaf_api_ki.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
namespace {
struct Language_Node_TV {Language_Node_TV* Left;Language_Node_TV* Parent;Language_Node_TV* Right;std::uint8_t Color,Nil;std::uint8_t pad1a[6];game_stl::String Key;std::int32_t Value;std::uint32_t Padding;};
static_assert(sizeof(Language_Node_TV)==0x48);
static_assert(offsetof(Language_Node_TV,Left)==0);
static_assert(offsetof(Language_Node_TV,Parent)==8);
static_assert(offsetof(Language_Node_TV,Right)==0x10);
static_assert(offsetof(Language_Node_TV,Color)==0x18);
static_assert(offsetof(Language_Node_TV,Nil)==0x19);
static_assert(offsetof(Language_Node_TV,Key)==0x20);
static_assert(offsetof(Language_Node_TV,Value)==0x40);
struct Language_Tree_TV {Language_Node_TV* Head;std::uint64_t Size;};
static_assert(offsetof(Language_Tree_TV,Size)==8);
struct Language_Search_TV {Language_Node_TV* Parent;std::uint32_t Left,Padding;Language_Node_TV* Bound;};
static_assert(offsetof(Language_Search_TV,Left)==8);
static_assert(offsetof(Language_Search_TV,Bound)==0x10);
struct Language_Input_TV {const char* Text;std::int32_t Value;std::uint32_t Padding;};
static_assert(offsetof(Language_Input_TV,Value)==8);
struct Thread_Epoch_TV {std::uint8_t pad0[0xd4];std::int32_t Epoch;};
static_assert(offsetof(Thread_Epoch_TV,Epoch)==0xd4);
}
namespace leaf {
void Set_Language_From_Steam_TV(void*,void* input) {
 auto* key=static_cast<game_stl::String*>(input);auto* tree=reimpl::at<Language_Tree_TV>(0x140a61b50);auto* guard=reimpl::at<std::int32_t>(0x140a61b60);
 auto** tls=reinterpret_cast<Thread_Epoch_TV**>(__readgsqword(0x58));
 if(*guard>tls[*reimpl::at<std::uint32_t>(0x140b3b9a0)]->Epoch) {
  reimpl::call<void>(0x14076a054,guard);
  if(*guard==-1) {
   auto* head=static_cast<Language_Node_TV*>(game_stl::Game_New(0x48));head->Left=head;head->Parent=head;head->Right=head;head->Color=1;head->Nil=1;tree->Head=head;
   reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(0x1407e7920));reimpl::call<void>(0x140769ff4,guard);
  }
 }
 if(!tree->Size) {
  // The first two entries use the original's explicit lower-bound insertion.
  for(int entry=0;entry<2;++entry) {
   auto* head=tree->Head;auto* added=static_cast<Language_Node_TV*>(game_stl::Game_New(0x48));
   added->Key.Pointer=nullptr;added->Key.Size=0;added->Key.Capacity=15;
   Assign_String_TA(&added->Key,reimpl::at<char>(entry?0x1408037e8:0x1408037e0),entry?6:7);added->Value=entry?2:0;
   added->Left=head;added->Parent=head;added->Right=head;added->Color=0;added->Nil=0;
   Language_Search_TV location;location.Parent=tree->Head->Parent;location.Left=0;auto* bound=tree->Head;
   for(auto* current=location.Parent;!current->Nil;) {
    location.Parent=current;auto common=current->Key.Size<added->Key.Size?current->Key.Size:added->Key.Size;
    int compare=std::memcmp(current->Key.c_str(),added->Key.c_str(),common);
    if(compare<0||(compare==0&&current->Key.Size<added->Key.Size)) {location.Left=0;current=current->Right;}
    else {location.Left=1;bound=current;current=current->Left;}
   }
   bool insert=bound->Nil!=0;
   if(!insert) {
    auto common=added->Key.Size<bound->Key.Size?added->Key.Size:bound->Key.Size;int compare=std::memcmp(added->Key.c_str(),bound->Key.c_str(),common);
    insert=compare<0||(compare==0&&added->Key.Size<bound->Key.Size);
   }
   if(insert) {if(tree->Size==0x38e38e38e38e38eULL)Throw_Vector_Too_Long_RZ();Insert_Tree_Node_QI(tree,&location,added);}
   else {game_stl::Tidy(&added->Key);game_stl::Game_Delete(added,0x48);}
  }
  constexpr std::uint64_t addresses[]={0x1408037f0,0x1408037f8,0x140803800,0x140803810,0x140803818,0x140803820,0x140803828,0x140803838,0x140803840,0x14080384c};
  constexpr std::int32_t values[]={1,4,5,6,9,8,7,3,7,10};
  for(int i=0;i<10;++i) {Language_Input_TV value;value.Text=reimpl::at<char>(addresses[i]);value.Value=values[i];std::uint64_t result[3];Insert_String_Integer_TF(tree,result,&value);}
 }
 Language_Search_TV found;String_Tree_Lower_Bound_KI(tree,&found,key);auto* node=found.Bound;
 if(!node->Nil&&!String_Less_Skip_First_IY(tree,key,&node->Key)&&node!=tree->Head) {
  auto* language=(&localization::Current_As<std::int32_t>());
  if(*language!=node->Value) {*language=node->Value;Debug_Printf("SteamClass::Set_Language_From_Steam -- Language (%s) set to %d",key->c_str(),node->Value);}
 } else Debug_Printf("SteamClass::Set_Language_From_Steam -- Failed to find matching language for: %s",key->c_str());
}
REIMPL_REPLACE(0x14006a480,leaf::Set_Language_From_Steam_TV);
}

#include "game/leaf/leaf_cd/leaf_api_cd.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_of/leaf_api_of.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
namespace {
struct Path_Spacing_TV {float X,Offset,Z;};
static_assert(sizeof(Path_Spacing_TV)==0xc);
static_assert(offsetof(Path_Spacing_TV,Offset)==4);
struct Path_Owner_TV {std::uint8_t pad0[0xb0];game_stl::Vector<Path_Spacing_TV> Spacing;std::uint8_t padc8[0x18];game_stl::Vector<std::uint32_t> Indices;};
static_assert(offsetof(Path_Owner_TV,Spacing)==0xb0);
static_assert(offsetof(Path_Owner_TV,Indices)==0xe0);
struct Path_Unit_TV {std::uint8_t pad0[0xa8];void* Movement;};
static_assert(offsetof(Path_Unit_TV,Movement)==0xa8);
struct Path_Cursor_TV {game_stl::Vector<std::uint64_t> Distances;alignas(8) std::uint8_t Path[0x48];std::uint8_t Tail[0x10];};
static_assert(sizeof(Path_Cursor_TV)==0x70);
static_assert(offsetof(Path_Cursor_TV,Path)==0x18);
}
namespace leaf {
void Offset_Path_To_Formation_TV(void* self,void* input,void* object,void* output) {
 if(!object)return;auto* owner=static_cast<Path_Owner_TV*>(self);auto* source=static_cast<game_stl::Vector<leaf_h::Record52>*>(input);
 auto count=static_cast<std::int32_t>(owner->Spacing.Last-owner->Spacing.First);
 if(static_cast<std::uint32_t>(source->Last-source->First)<2||!count)return;
 reimpl::original<void(*)(void*)>(0x14054e720)(output);
 Path_Cursor_TV cursor;leaf::Construct_Path_Cursor_T(&cursor,input);
 auto* movement=static_cast<Path_Unit_TV*>(object)->Movement;
 if(movement)for(std::uint32_t i=0;i<static_cast<std::uint32_t>(source->Last-source->First);++i) {
  float x,y,dx,dy;
  if(!i) {
   auto* a=static_cast<float*>(Get_Entry_Clamped(input,0));x=a[0];y=a[1];auto* b=static_cast<float*>(Get_Entry_Clamped(input,1));dx=b[0]-x;dy=b[1]-y;
   float length=dx*dx+dy*dy;
   if(length>0) {
    auto bits=std::bit_cast<std::int32_t>(length);float inv=std::bit_cast<float>(static_cast<std::uint32_t>(0x5f375a86-(bits>>1)));float half=length*0.5f;
    inv*=1.5f-(half*inv)*inv;inv*=1.5f-(half*inv)*inv;dx*=inv;dy=inv*dy;
   }
   length=foundation::Square_Root(dx*dx+dy*dy);
   if(length>0) {float inverse=1.0f/length;dx*=inverse;dy*=inverse;}
  } else {float sample[6];auto* result=Path_Bisector_OF(&cursor,sample,i-1);x=result[0];y=result[1];dx=result[2];dy=result[3];}
  dy=std::bit_cast<float>(std::bit_cast<std::uint32_t>(dy)^0x80000000U);
  float distance=Path_Length_Before_CD(input,i)/ engine::pathfinding::Path_Sample_Interval();
  auto index=static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(distance)));auto maximum=static_cast<std::uint32_t>(count-1);if(index>maximum)index=maximum;
  auto value=index<owner->Indices.size()?owner->Indices.First[index]:0;float shape[4];Record12_Copy_At_Index_Or_Zero(movement,shape,value);
  auto* spacing=index<owner->Spacing.size()?owner->Spacing.First+index:reimpl::at<Path_Spacing_TV>(0x140b2f130);
  float offset=spacing->Offset+shape[1],step=offset/5.0f;
  while(offset!=0.0f) {
   float point[3]={x+dy*offset,y+dx*offset,0};
   if(reimpl::original<bool(*)(void*,void*,std::uintptr_t,std::uint32_t)>(0x14050e0c0)(&engine::modes::Collision_Grid(),object,reinterpret_cast<std::uintptr_t>(point),0))break;
   offset-=step;auto magnitude=static_cast<float>(foundation::Absolute(static_cast<double>(offset)));
   auto step_magnitude=static_cast<float>(foundation::Absolute(static_cast<double>(step)));
   if(step_magnitude>=magnitude) {offset=0;break;}
  }
  float position[3]={x+dy*offset,y+dx*offset,0};std::uint32_t zero[3]={};leaf_h::Record52 record;
  auto* result=leaf_h::Construct_Record52(&record,reinterpret_cast<const std::uint32_t*>(position),zero);
  auto* dest=static_cast<game_stl::Vector<leaf_h::Record52>*>(output);
  if(dest->Last==dest->End)Insert_Record52_SZ(dest,dest->Last,result);
  else {leaf_h::ToolTipInfo_Assign(reinterpret_cast<leaf_h::ToolTipInfo*>(dest->Last),reinterpret_cast<const leaf_h::ToolTipInfo*>(result));++dest->Last;}
 }
 reinterpret_cast<LocomotorSubObject*>(cursor.Path)->~LocomotorSubObject();if(cursor.Distances.First)game_stl::Free_Storage(&cursor.Distances);
}
REIMPL_REPLACE(0x140413340,leaf::Offset_Path_To_Formation_TV);
}

#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
namespace {
struct Lobby_Player_TV {game_stl::WString Name;std::uint8_t pad20[0x70];std::uint32_t Color,Faction,Team;std::uint8_t pad9c[0x24];std::uint8_t AI;std::uint8_t padc1[3];std::uint8_t Disabled;std::uint8_t padc5[0x93];std::uint32_t Difficulty;};
static_assert(offsetof(Lobby_Player_TV,Color)==0x90);
static_assert(offsetof(Lobby_Player_TV,Faction)==0x94);
static_assert(offsetof(Lobby_Player_TV,Team)==0x98);
static_assert(offsetof(Lobby_Player_TV,AI)==0xc0);
static_assert(offsetof(Lobby_Player_TV,Disabled)==0xc4);
static_assert(offsetof(Lobby_Player_TV,Difficulty)==0x158);
struct Lobby_Style_TV {game_stl::WString Text;std::uint64_t Font;std::uint32_t Flags;float Color_A[4],Color_B[4];std::uint8_t Adjust,Adjust_B;std::uint8_t pad4e[2];std::uint32_t Align,Wrap;};
static_assert(sizeof(Lobby_Style_TV)==0x58);
static_assert(offsetof(Lobby_Style_TV,Font)==0x20);
static_assert(offsetof(Lobby_Style_TV,Flags)==0x28);
static_assert(offsetof(Lobby_Style_TV,Color_A)==0x2c);
static_assert(offsetof(Lobby_Style_TV,Color_B)==0x3c);
static_assert(offsetof(Lobby_Style_TV,Adjust)==0x4c);
static_assert(offsetof(Lobby_Style_TV,Adjust_B)==0x4d);
static_assert(offsetof(Lobby_Style_TV,Align)==0x50);
static_assert(offsetof(Lobby_Style_TV,Wrap)==0x54);
}
namespace leaf {
void Refresh_Lobby_Player_TV(void* self,std::uintptr_t,std::int32_t dialog,std::int32_t slot,std::uint32_t mode,std::uintptr_t,const std::uint8_t* used_colors) {
 auto* player=static_cast<Lobby_Player_TV*>(self);float colors[3][4];
 Copy_Float4(colors[0],static_cast<float*>(engine::graphics::Palette_Color(5)));
 Copy_Float4(colors[1],static_cast<float*>(engine::graphics::Palette_Color(15)));
 Copy_Float4(colors[2],static_cast<float*>(engine::graphics::Palette_Color(2)));
 auto* gui=engine::ui::Primary_GUI_Field<void,0>();
 auto key=[&](std::uint64_t table) {game_stl::String text{};game_stl::Construct_Empty(&text);auto* data=reimpl::at<const char*>(table)[static_cast<std::int64_t>(slot)];Assign_String_TA(&text,data,std::strlen(data));return text;};
 auto set=[&](std::uint64_t table,std::uint32_t value) {auto text=key(table);engine::ui::Select_Named_Combobox_Item(gui,dialog,&text,value);game_stl::Tidy(&text);};
 auto visible=[&](game_stl::String* text,std::uint8_t value) {Set_Gadget_Visible_NY(gui,dialog,reinterpret_cast<std::string*>(text),value);};
 if(!player->Disabled) {
  if(!player->AI) {
   auto text=key(0x140a11f40);engine::ui::Remove_Named_Combobox_Item(gui,dialog,&text,1);game_stl::Tidy(&text);
   text=key(0x140a11f40);auto* original=static_cast<Lobby_Style_TV*>(Find_Override_Record_KW(gui,engine::ui::Current_UI_Dialog(),&text,12));
   Lobby_Style_TV style;Copy_Construct_WString(&style.Text,&original->Text);style.Font=original->Font;style.Flags=original->Flags;
   Copy_Float4(style.Color_A,original->Color_A);Copy_Float4(style.Color_B,original->Color_B);style.Adjust=original->Adjust;style.Adjust_B=original->Adjust_B;style.Align=original->Align;style.Wrap=original->Wrap;game_stl::Tidy(&text);
   text=key(0x140a11f40);
   engine::ui::Add_Named_Combobox_Item(gui,dialog,reinterpret_cast<std::string*>(&text),self,1,style.Color_A,style.Color_B,0,1);
   game_stl::Tidy(&text);game_stl::Tidy(&style.Text);
  } else {
   set(0x140a11f40,player->Difficulty+2);auto text=key(0x140a120d0);visible(&text,1);game_stl::Tidy(&text);Set_Player_Status_Image_TN(dialog,static_cast<std::uint32_t>(slot),2);
  }
  if((((mode-1)&0xfffffffcU)!=0||mode==3)&&player->Color<9&&used_colors[static_cast<std::int32_t>(player->Color)]==1) {
   for(std::int32_t i=0;i<9;++i)if(!used_colors[i]) {player->Color=static_cast<std::uint32_t>(i);break;}
  }
  set(0x140a11fe0,player->Color);set(0x140a11f90,player->Faction);
  if(*reimpl::at<std::int32_t>(0x140a11f8c)!=1)set(0x140a12030,player->Team);
  if(mode==4) {
   auto text=key(0x140a120d0);auto* manager=static_cast<void*>(engine::steam::Get_Lobby());
   bool active=reimpl::original<bool(*)(void*,const void*)>(0x1400719f0)(manager,self);visible(&text,static_cast<std::uint8_t>(active));game_stl::Tidy(&text);Set_Player_Status_Image_TN(dialog,static_cast<std::uint32_t>(slot),2);
  } else if(mode==1) {auto text=key(0x140a120d0);auto active=Broadcaster_Player_Active_By_Name_SS(engine::net::Broadcaster_Field<void>(0x0),self);visible(&text,static_cast<std::uint8_t>(active));game_stl::Tidy(&text);}
 }
 // Color destructors at 0x1401f9440 are the recovered empty routine.

}
REIMPL_REPLACE(0x1401023d0,leaf::Refresh_Lobby_Player_TV);
}

#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
namespace {
struct Debug_Line_TV {void* Line;void* Renderer;void* Model;std::uint8_t Active;std::uint8_t pad19[7];};
static_assert(sizeof(Debug_Line_TV)==0x20);
static_assert(offsetof(Debug_Line_TV,Line)==0);
static_assert(offsetof(Debug_Line_TV,Renderer)==8);
static_assert(offsetof(Debug_Line_TV,Model)==0x10);
static_assert(offsetof(Debug_Line_TV,Active)==0x18);
struct Debug_Line_Owner_TV {std::uint8_t pad0[0x1e0];game_stl::Vector<std::uint64_t> Lines;};
static_assert(offsetof(Debug_Line_Owner_TV,Lines)==0x1e0);
}
namespace leaf {
void Draw_Bounds_Lines_TV(void* self,const float* bounds,float height) {
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // signature from call site 0x140416efa: rcx current mode; RAX renderer, slot 32.
 using Get=void*(*)(void*);void* renderer=(*static_cast<Get**>(mode))[32](mode);
 float color[8];engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,255,255,0,255);
 float points[4][3]={{bounds[0]-bounds[3],bounds[1]+bounds[4],height},{bounds[0]+bounds[3],bounds[1]+bounds[4],height},{bounds[0]+bounds[3],bounds[1]-bounds[4],height},{bounds[0]-bounds[3],bounds[1]-bounds[4],height}};
 auto* owner=static_cast<Debug_Line_Owner_TV*>(self);
 for(int i=0;i<4;++i) {
  auto* storage=game_stl::Game_New(0x20);auto* line=storage?static_cast<Debug_Line_TV*>(Construct_Line_Holder_OY(storage,0)):nullptr;
  auto* texture=engine::config::Game_Constants_Field<game_stl::String,0x70>()->c_str();auto* old=line->Renderer;
  if(old&&old!=renderer&&line->Model) {
   // signature from call sites 0x140417001/1139/1261/1386: rcx old renderer, rdx model; slot 6.
   using Remove=void(*)(void*,void*);(*static_cast<Remove**>(old))[6](old,line->Model);
  }
  line->Renderer=renderer;
  if(Create_Line_SI(line->Line,points[i],points[(i+1)%4],texture,color,2.0f,nullptr,1)&&(!line->Active||old!=line->Renderer)) {
   line->Active=1;storage=game_stl::Game_New(0x150);void* model=storage?ModelClass_Construct_RO(storage):nullptr;
   auto* current=line->Model;
   if(current!=model) {
    if(current) {
     // signature from call sites 0x140417083/11b3/12db/13fb: rcx old model; slot 1, return ignored.
     using Release=void(*)(void*);(*static_cast<Release**>(current))[1](current);
    }
    line->Model=model;current=model;
    if(model) {
     // signature from call sites 0x140417095/11c5/12ed/140d: rcx new model; slot 0, return ignored.
     using Add=void(*)(void*);(*static_cast<Add**>(model))[0](model);current=line->Model;
    }
   }
   engine::graphics::Set_Model_Renderable(current,nullptr);
   engine::graphics::Set_Model_Renderable(line->Model,line->Line);
   // signature from call sites 0x1404170b9/11e9/1311/1431: rcx renderer, rdx model; slot 5.
   using Add=void(*)(void*,void*);(*static_cast<Add**>(line->Renderer))[5](line->Renderer,line->Model);
  }
  auto pointer=reinterpret_cast<std::uint64_t>(line);
  if(owner->Lines.Last==owner->Lines.End)Insert_Qword_Vector_TB(&owner->Lines,owner->Lines.Last,&pointer);else {*owner->Lines.Last=pointer;++owner->Lines.Last;}
 }

}
REIMPL_REPLACE(0x140416ec0,leaf::Draw_Bounds_Lines_TV);
}

#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_lr/leaf_api_lr.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/core/debug.hpp"
namespace {
// Fleet selection records, established by 0x1402bd500; original names unknown.
struct Fleet_Pathfinder_TV {std::uint8_t pad0[0x32];std::uint8_t Enabled;};
struct Fleet_Object_TV {std::uint8_t pad0[0x58];std::int32_t Owner;std::uint8_t pad5c[0x154];Fleet_Pathfinder_TV* Pathfinder;std::uint8_t pad1b8[0x17e];std::uint8_t Container,Grouped;};
struct Fleet_Type_TV {std::uint8_t pad0[0xec];std::int32_t Id;std::uint8_t padf0[8];game_stl::String Name;};
struct Fleet_Faction_TV {std::uint8_t pad0[0x2cd0];std::int32_t Budget;};
struct Fleet_Player_TV {std::uint8_t pad0[0x68];Fleet_Faction_TV* Faction;};
static_assert(offsetof(Fleet_Pathfinder_TV,Enabled)==0x32);
static_assert(offsetof(Fleet_Object_TV,Owner)==0x58);
static_assert(offsetof(Fleet_Object_TV,Pathfinder)==0x1b0);
static_assert(offsetof(Fleet_Object_TV,Container)==0x336);
static_assert(offsetof(Fleet_Object_TV,Grouped)==0x337);
static_assert(offsetof(Fleet_Type_TV,Id)==0xec);
static_assert(offsetof(Fleet_Type_TV,Name)==0xf8);
static_assert(offsetof(Fleet_Faction_TV,Budget)==0x2cd0);
static_assert(offsetof(Fleet_Player_TV,Faction)==0x68);
struct Fleet_Group_TV {Fleet_Group_TV *Next,*Prev;std::int32_t Key;std::uint32_t Pad;game_stl::Vector<std::uint64_t> Objects;};
struct Fleet_Map_TV {std::uint8_t Traits;std::uint8_t Pad[3];float Load;Fleet_Group_TV* Head;std::uint64_t Size;game_stl::Vector<std::uint64_t> Buckets;std::uint64_t Mask,Max_Index;};
static_assert(sizeof(Fleet_Group_TV)==0x30);
static_assert(offsetof(Fleet_Group_TV,Next)==0);
static_assert(offsetof(Fleet_Group_TV,Prev)==8);
static_assert(offsetof(Fleet_Group_TV,Key)==0x10);
static_assert(offsetof(Fleet_Group_TV,Objects)==0x18);
static_assert(sizeof(Fleet_Map_TV)==0x40);
static_assert(offsetof(Fleet_Map_TV,Traits)==0);
static_assert(offsetof(Fleet_Map_TV,Load)==4);
static_assert(offsetof(Fleet_Map_TV,Head)==8);
static_assert(offsetof(Fleet_Map_TV,Size)==0x10);
static_assert(offsetof(Fleet_Map_TV,Buckets)==0x18);
static_assert(offsetof(Fleet_Map_TV,Mask)==0x30);
static_assert(offsetof(Fleet_Map_TV,Max_Index)==0x38);
using Fleet_Vector_TV=DynamicVectorClass<void*>;
void Fleet_Append_TV(Fleet_Vector_TV* vector,void* object) {
 if(vector->VectorMax<=vector->ActiveCount) {auto capacity=vector->VectorMax;auto growth=capacity/10;if(growth<10)growth=10;leaf::Resize_Pointer_Vector_BV(vector,static_cast<std::uint32_t>(capacity+growth),0,1);}
 vector->Vector[vector->ActiveCount]=object;++vector->ActiveCount;
}
void Fleet_Free_TV(Fleet_Vector_TV* vector) {
 engine::modes::Install_Vector_Table(vector,engine::modes::Vector_Kind::Object_Pointers); // DynamicVectorClass<GameObjectClass*> RTTI.
 if(vector->Vector) {
  if(!vector->IsAllocated)game_stl::Game_Delete(vector->Vector,0);
  else {using Heap=void*(*)();using Free=int(*)(void*,std::uint32_t,void*);auto heap=(*reimpl::at<Heap>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<Free>(reimpl::Import::KERNEL32_HeapFree))(heap,0,vector->Vector);}
 }
}
}
namespace leaf {
void Partition_Fleet_For_Battle_TV(void*,void* input,void* selected,void* rejected,void* preferred_type,std::uint8_t prefer_pathfinder) {
 auto* source=static_cast<Fleet_Vector_TV*>(input);auto* chosen=static_cast<Fleet_Vector_TV*>(selected);auto* excluded=static_cast<Fleet_Vector_TV*>(rejected);
 if(!source||!source->ActiveCount)return;
 auto type=[](void* o){return static_cast<Fleet_Type_TV*>(GameObject_Get_Effective_Type_OV(o));};
 auto flagged=[&](void* o,std::int32_t bit,std::int32_t table){return leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type(o)),bit,table);};
 auto expanded=[&](void* o,auto&& visit,bool check_null) {
  Fleet_Vector_TV temp{};engine::modes::Install_Vector_Table(&temp,engine::modes::Vector_Kind::Object_Pointers);Append_Contained_Objects_CF(o,&temp,0);
  for(std::int32_t j=0;j<temp.ActiveCount;++j){auto* child=temp.Vector[j];if(!check_null||child)visit(child);}
  Fleet_Free_TV(&temp);
 };
 for(std::int32_t i=0;i<source->ActiveCount;++i)if(auto* o=static_cast<Fleet_Object_TV*>(source->Vector[i])) {
  auto visit=[&](void* child){if(flagged(child,0x2c,2))Fleet_Append_TV(chosen,child);};
  if(o->Container==0xff)visit(o);else expanded(o,visit,true);
 }
 if(preferred_type) {
  bool found=false;
  for(std::int32_t i=0;i<source->ActiveCount;++i)if(auto* o=static_cast<Fleet_Object_TV*>(source->Vector[i])) {
   auto visit=[&](void* child){if(type(child)==preferred_type&&!found){Fleet_Append_TV(chosen,child);found=true;}else if(!flagged(child,0x2c,2))Fleet_Append_TV(excluded,child);};
   if(o->Container==0xff)visit(o);else expanded(o,visit,true);
  }
  if(found)return;
 }
 if(prefer_pathfinder) {
  bool found=false;
  for(std::int32_t i=0;i<source->ActiveCount;++i) {
   auto* o=static_cast<Fleet_Object_TV*>(source->Vector[i]);
   if(o->Container==0xff) {
    if(o->Pathfinder&&o->Pathfinder->Enabled&&!found){Fleet_Append_TV(chosen,o);found=true;}
    else if(!flagged(o,0x2c,2))Fleet_Append_TV(excluded,o);
   } else expanded(o,[&](void* child){auto* unit=static_cast<Fleet_Object_TV*>(child);
    if(!unit->Pathfinder||!unit->Pathfinder->Enabled){if(!flagged(child,0x2c,2))Fleet_Append_TV(excluded,child);}
    else {
     if(found)for(std::int32_t j=0;j<chosen->ActiveCount;++j)Debug_Printf("---- %s\012",type(chosen->Vector[j])->Name.c_str());
     Debug_Printf("Setting pathfinder for space battle - %s\012",type(child)->Name.c_str());Fleet_Append_TV(chosen,child);found=true;
    }
   },true);
  }
  if(found)return;
 }
 chosen->ActiveCount=0;excluded->ActiveCount=0;
 auto* player=static_cast<Fleet_Player_TV*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),static_cast<Fleet_Object_TV*>(source->Vector[0])->Owner));
 auto* faction=player?player->Faction:nullptr;if(!faction)faction=static_cast<Fleet_Faction_TV*>(First_Element_With_Flag_108((&engine::factions::Primary())));
 Fleet_Map_TV map{};map.Head=static_cast<Fleet_Group_TV*>(game_stl::Game_New(0x30));map.Head->Next=map.Head;map.Head->Prev=map.Head;map.Load=1.0f;map.Mask=7;map.Max_Index=8;
 Assign_Qword_Storage_KO(&map.Buckets,16,reinterpret_cast<std::uint64_t>(map.Head));
 float budget=static_cast<float>(faction->Budget);std::int32_t units=0,grouped=0;
 for(std::int32_t i=0;i<source->ActiveCount;++i) {
  auto* o=static_cast<Fleet_Object_TV*>(source->Vector[i]);
  auto visit=[&](void* child) {
   if(static_cast<Fleet_Object_TV*>(child)->Grouped==0xff) {
    auto key=type(child)->Id;alignas(8) std::uint8_t result[64];auto* node=*static_cast<Fleet_Group_TV**>(Insert_Id_Vector_LR(&map,result,&key));auto value=reinterpret_cast<std::uint64_t>(child);
    if(node->Objects.Last==node->Objects.End)Insert_Qword_Vector_TB(&node->Objects,node->Objects.Last,&value);else {*node->Objects.Last=value;++node->Objects.Last;}++grouped;
   } else if(budget>static_cast<float>(units)){Fleet_Append_TV(chosen,child);++units;}else Fleet_Append_TV(excluded,child);
  };
  if(o->Container==0xff||flagged(o,0x5e,-1))visit(o);else expanded(o,visit,false);
 }
 auto cost=[&](Fleet_Group_TV* node){return Field_Pair_By_Index(type(reinterpret_cast<void*>(node->Objects.First[0])),2);};
 auto pop=[&](Fleet_Group_TV* node){auto* last=node->Objects.Last;Fleet_Append_TV(chosen,reinterpret_cast<void*>(last[-1]));--node->Objects.Last;};
 for(auto* node=map.Head->Next;node!=map.Head;node=node->Next) {
  auto price=cost(node);
  if(price<=0){for(std::uint64_t i=0;i<node->Objects.size();i=static_cast<std::uint32_t>(i+1)){Fleet_Append_TV(chosen,reinterpret_cast<void*>(node->Objects.First[i]));--grouped;}if(node->Objects.size())node->Objects.Last=node->Objects.First;}
  else if(budget>=static_cast<float>(price)){pop(node);--grouped;budget-=static_cast<float>(price);}
 }
 if(grouped>0) {
  std::uint32_t spent=0;
  for(auto* node=map.Head->Next;node!=map.Head;node=node->Next)if(node->Objects.size()) {
   auto price=cost(node);if(price>0) {
    auto count=node->Objects.size();float allocation=(static_cast<float>(count)/static_cast<float>(grouped))*budget+0.5f;
    auto take=_mm_cvttss_si32(_mm_set_ss(allocation))/price;auto size=static_cast<std::int32_t>(count);if(take>=size)take=size;
    for(std::int32_t i=0;i<take;++i)pop(node);
    spent+=static_cast<std::uint32_t>(take)*static_cast<std::uint32_t>(price);
   }
  }
  budget-=static_cast<float>(static_cast<std::int32_t>(spent));
  for(auto* node=map.Head->Next;node!=map.Head;node=node->Next)if(node->Objects.size()) {auto price=cost(node);while(budget>=static_cast<float>(price)&&node->Objects.size()){pop(node);budget-=static_cast<float>(price);}}
  for(auto* node=map.Head->Next;node!=map.Head;node=node->Next)for(std::uint64_t i=0;i<node->Objects.size();i=static_cast<std::uint32_t>(i+1))Fleet_Append_TV(excluded,reinterpret_cast<void*>(node->Objects.First[i]));
 }
 game_stl::Deallocate_Bytes(map.Buckets.First,static_cast<std::uint64_t>(map.Buckets.Last-map.Buckets.First)*8);map.Buckets={};Free_Chain_Nodes_JK(&map.Head,map.Head);game_stl::Game_Delete(map.Head,0x30);
}
REIMPL_REPLACE(0x1402bd500,leaf::Partition_Fleet_For_Battle_TV);
}
