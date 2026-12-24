#include "tutorial_state.hpp"
#include "game/text/font_manager.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_pi/leaf_api_pi.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_lz/leaf_api_lz.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include <windows.h>
#include <stdexcept>
namespace engine::tutorial {
namespace {
void Clear_Buffer(void* raw) noexcept {
 auto& vector=*static_cast<DynamicVectorClass<void*>*>(raw);
 if(vector.Vector){if(vector.IsAllocated)HeapFree(GetProcessHeap(),0,vector.Vector);else foundation::Deallocate(vector.Vector);}
 vector.Vector=nullptr;vector.ActiveCount=0;vector.VectorMax=0;
}
void Clear_Strings(void* raw) noexcept {
 auto& vector=*static_cast<DynamicVectorClass<game_stl::String>*>(raw);
 if(vector.Vector){
  if(vector.IsAllocated)HeapFree(GetProcessHeap(),0,vector.Vector);
  else{auto* cookie=reinterpret_cast<std::uint64_t*>(vector.Vector)-1;for(auto i=*cookie;i;--i)game_stl::Tidy(vector.Vector+i-1);foundation::Deallocate(cookie);}
 }
 vector.Vector=nullptr;vector.ActiveCount=0;vector.VectorMax=0;
}
template<bool Strings,bool Arrays> void* Delete_Vector(void* raw,std::uint32_t flags){
 if constexpr(Arrays)if(flags&2){
  auto* cookie=reinterpret_cast<std::uint64_t*>(raw)-1;const auto count=*cookie;auto* end=static_cast<unsigned char*>(raw)+count*0x18;
  for(auto remaining=count;remaining;--remaining){end-=0x18;if constexpr(Strings)Clear_Strings(end);else Clear_Buffer(end);}
  if(flags&1)foundation::Deallocate_Sized(cookie,count*0x18+8);return cookie;
 }
 if constexpr(Strings)Clear_Strings(raw);else Clear_Buffer(raw);if(flags&1)foundation::Deallocate_Sized(raw,0x18);return raw;
}
struct Vector_Table {void*(*Delete)(void*,std::uint32_t);};
const Vector_Table Buffer_Table{Delete_Vector<false,false>},Object_Table{Delete_Vector<false,true>},String_Table{Delete_Vector<true,true>};
template<class T>void Empty(DynamicVectorClass<T>& vector){vector.VTable=const_cast<Vector_Table*>(&Buffer_Table);vector.Vector=nullptr;vector.ActiveCount=0;vector.VectorMax=0;vector.IsAllocated=0;}
void Clear_Records(DynamicVectorClass<Record*>& vector) noexcept {
 for(int i=0;i<vector.ActiveCount;++i)if(auto* record=vector.Vector[i]){game_stl::Tidy(&record->Description);game_stl::Tidy(&record->Name);foundation::Deallocate_Sized(record,sizeof(Record));}
 Clear_Buffer(&vector);
}
void Release_Font(Tutorial_State& state) noexcept {if(state.Font){engine::text::Release_Font(engine::text::Font_Manager(),state.Font);state.Font=nullptr;}}
struct Owner {
 Tutorial_State Value{};bool Constructed=false;
 Owner(){engine::text::Font_Manager();Construct(&Value);Constructed=true;}
 ~Owner(){if(Constructed)Destroy(&Value);}
};
Owner& Instance(){static Owner owner;return owner;}
}
void* Construct(void* raw){
 if(!raw)throw std::invalid_argument("Tutorial state owner");
 auto& state=*static_cast<Tutorial_State*>(raw);state=Tutorial_State{};
 Empty(state.Events);Empty(state.PendingEvents);Empty(state.Ships);Empty(state.PendingShips);Empty(state.Factions);
 Empty(state.Names);state.Names.VTable=const_cast<Vector_Table*>(&String_Table);
 Empty(state.Objects);Empty(state.ObjectList0);Empty(state.ObjectList1);Empty(state.ObjectList2);Empty(state.ObjectList3);Empty(state.ObjectList4);
 for(auto* vector:{&state.Objects,&state.ObjectList0,&state.ObjectList1,&state.ObjectList2,&state.ObjectList3,&state.ObjectList4})vector->VTable=const_cast<Vector_Table*>(&Object_Table);
 for(auto* text:{&state.Name,&state.Description,&state.Trigger,&state.Target,&state.Message,&state.Hint,&state.Action})game_stl::Construct_Empty(text);
 state.EnabledFlags=1;state.Weight=-1;state.InvalidId=~std::uint64_t{0};state.Active=1;state.ActionFlags=1;state.ObjectFlags=0x01010101;state.ObjectFlags2=1;return raw;
}
void Reset(void* raw) noexcept {
 auto& state=*static_cast<Tutorial_State*>(raw);auto* bytes=static_cast<unsigned char*>(raw);
 bytes[0x40]=1;state.NameState=0;state.MessageFlag=0;state.Link0=state.Link1=state.Link2=state.Link3=0;state.EventFlag=0;bytes[0x70]=0;state.Weight=-1;bytes[0x299]=bytes[0x29a]=1;
 Clear_Records(state.Events);Clear_Records(state.PendingEvents);Clear_Buffer(&state.Factions);
}
void Destroy(void* raw) noexcept {
 auto& state=*static_cast<Tutorial_State*>(raw);Clear_Records(state.Events);Clear_Records(state.PendingEvents);
 void* vectors[]={&state.ObjectList4,&state.ObjectList3,&state.ObjectList2,&state.ObjectList1,&state.ObjectList0,&state.Objects};for(void* vector:vectors)Clear_Buffer(vector);
 Clear_Strings(&state.Names);
 for(auto* text:{&state.Action,&state.Hint,&state.Message,&state.Target,&state.Trigger,&state.Description,&state.Name})game_stl::Tidy(text);
 Clear_Buffer(&state.Factions);Clear_Buffer(&state.PendingShips);Clear_Buffer(&state.Ships);Release_Font(state);state.Show=nullptr;state.Leaving=nullptr;
}
bool Initialize(void* raw,Show_Callback show,Leaving_Callback leaving,void* font){
 if(!raw)throw std::invalid_argument("Tutorial state owner");
 auto& state=*static_cast<Tutorial_State*>(raw);
 if(font && !engine::text::Retain_Font(engine::text::Font_Manager(),font))throw std::invalid_argument("Tutorial font is not cached");
 auto* previous=state.Font;state.Show=show;state.Leaving=leaving;state.Font=font;reinterpret_cast<unsigned char*>(raw)[0x40]=1;
 if(previous)engine::text::Release_Font(engine::text::Font_Manager(),previous);return true;
}
void Clear_Event_Records(void* raw,bool pending) noexcept {auto& state=*static_cast<Tutorial_State*>(raw);Clear_Records(pending?state.PendingEvents:state.Events);}
void Show(void* raw,const char* text,std::uint8_t flag){if(auto callback=static_cast<Tutorial_State*>(raw)->Show)callback(text,flag);}
Tutorial_State& State(){auto& owner=Instance();if(!owner.Constructed){Construct(&owner.Value);owner.Constructed=true;}return owner.Value;}
void Initialize_Owned(){State();}
void Shutdown_Owned() noexcept {auto& owner=Instance();if(owner.Constructed){Destroy(&owner.Value);owner.Constructed=false;}}
void Release_Font_Binding() noexcept {auto& owner=Instance();if(owner.Constructed)Release_Font(owner.Value);}
void* Field_Storage(std::size_t offset){if(offset>=sizeof(Tutorial_State))throw std::out_of_range("Tutorial state offset");return reinterpret_cast<unsigned char*>(&State())+offset;}
}
namespace leaf {
void Destroy_Two_String_Record_Array_OV(void* self){engine::tutorial::Clear_Event_Records(self,false);}
void Destroy_Named_Records_OU(void* self){engine::tutorial::Clear_Event_Records(self,true);}
void* Construct_Tutorial_State_KR(void* self){return engine::tutorial::Construct(self);}
void Destroy_Named_Owner_PI(void* self){engine::tutorial::Destroy(self);}
void Reset_Owner_And_Storage_QE(void* self){engine::tutorial::Reset(self);}
void Show_Tutorial_LZ(void* self,const char* text,std::uint8_t flag){engine::tutorial::Show(self,text,flag);}
}
REIMPL_REPLACE(0x140446620,leaf::Destroy_Two_String_Record_Array_OV);
REIMPL_REPLACE(0x1404464c0,leaf::Destroy_Named_Records_OU);
REIMPL_REPLACE(0x140445ad0,leaf::Construct_Tutorial_State_KR);
REIMPL_REPLACE(0x140445e10,leaf::Destroy_Named_Owner_PI);
REIMPL_REPLACE(0x140448dc0,leaf::Reset_Owner_And_Storage_QE);
REIMPL_REPLACE(0x140446c70,leaf::Show_Tutorial_LZ);
REIMPL_REPLACE(0x140447190,engine::tutorial::Initialize);
