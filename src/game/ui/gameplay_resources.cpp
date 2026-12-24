#include "game/text/text_record.hpp"
#include "gameplay_resources.hpp"
#include "game/config/game_constants.hpp"
#include "game/text/font_manager.hpp"
#include "game/gameobject/removal_runtime.hpp"
#include "game/render/ref_count.hpp"
#include "game/render/texture_references.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/core/debug.hpp"
#include <memory>
#include <stdexcept>
#include <utility>
namespace engine::ui {
namespace {
struct Fonts {void* Values[2]{};~Fonts(){Release_Gameplay_Fonts();}};
Fonts& Font_Owner(){(void)engine::text::Font_Manager();static Fonts fonts;return fonts;}
struct Empty {game_stl::String Name{};Empty(){game_stl::Construct_Empty(&Name);}~Empty(){game_stl::Tidy(&Name);}};
Empty& Empty_Owner(){static Empty empty;return empty;}
constexpr std::size_t list_offsets[]={0x708,0x840,0x978,0xab0,0xbe8};
struct Textures {
 std::uint8_t Prefix[0x60];RefCountClass* Selection;std::uint8_t Padding68[0x30];RefCountClass* Extra;
 std::uint8_t Paddinga0[0x90];engine::graphics::Texture_References Banks[5][13];RefCountClass* Primary[13];RefCountClass* Secondary[13];
};
static_assert(offsetof(Textures,Banks)==0x130&&offsetof(Textures,Primary)==0x748&&offsetof(Textures,Secondary)==0x7b0);
void Release(RefCountClass* p){if(p)engine::graphics::Release_Owned_Render_Reference(p);}
struct Temporary {
 RefCountClass* Value;
 explicit Temporary(void* p):Value(static_cast<RefCountClass*>(p)){if(Value)Value->AddRef();}
 ~Temporary(){Release(Value);}
};
struct Bank_Stage {
 engine::graphics::Texture_References Value{};
 explicit Bank_Stage(std::uint32_t flags){engine::graphics::Initialize_Texture_References(Value);Value.Flags=flags&0x80000000u;}
 ~Bank_Stage(){Clear_Gameplay_Texture_Bank(&Value);}
};
void Load_Bank(engine::graphics::Texture_References& destination,void* constants,unsigned bank,unsigned group,const Gameplay_Texture_Source& source){
 Bank_Stage pending(destination.Flags);auto& v=pending.Value;
 const auto count=Gameplay_Texture_Count(constants,bank,group);
 for(int i=0;i<count;++i){auto* name=Gameplay_Texture_Name(constants,bank,group,i);Temporary texture(source.Load(source.Context,name->c_str()));if(!texture.Value)continue;
  const auto capacity=static_cast<int>(v.Flags&0x7fffffffu);if(v.Count>=capacity)engine::graphics::Resize_Texture_References(&v,capacity+(capacity/10<10?10:capacity/10),0,1);
  auto*& slot=*reinterpret_cast<RefCountClass**>(&v.Data[v.Count]);slot=nullptr;Replace_Gameplay_Texture(slot,texture.Value);++v.Count;
 }
 Clear_Gameplay_Texture_Bank(&destination);std::swap(destination,pending.Value);
}
void* Load_Actual(void*,const char* name){return leaf::Load_Texture_Wrapper_BT(name,1,1);}
}
void Prime_Gameplay_Resources(){(void)engine::text::Text_Records();(void)Font_Owner();(void)gameobject::Removal_Callbacks();}
void*& Gameplay_Font(unsigned index){if(index>1)throw std::out_of_range("Gameplay font index");return Font_Owner().Values[index];}
void Initialize_Gameplay_Fonts(){
 auto* manager=engine::text::Font_Manager();
 if(!Gameplay_Font(0))Gameplay_Font(0)=engine::text::Acquire_Font(manager,engine::config::Game_Constants_Field<void,0x3a8>(),*engine::config::Game_Constants_Field<std::int32_t,0x3c8>(),1,0,0,1);
 if(!Gameplay_Font(1))Gameplay_Font(1)=engine::text::Acquire_Font(manager,engine::config::Game_Constants_Field<void,0x3d0>(),*engine::config::Game_Constants_Field<std::int32_t,0x3f0>(),1,0,0,1);
}
void Release_Gameplay_Fonts(){for(auto& font:Font_Owner().Values)if(font){engine::text::Release_Font(engine::text::Font_Manager(),font);font=nullptr;}}
game_stl::String* Empty_Gameplay_Texture_Name(){return &Empty_Owner().Name;}
void Destroy_Empty_Gameplay_Texture_Name(){game_stl::Tidy(Empty_Gameplay_Texture_Name());}
std::int32_t Gameplay_Texture_Count(void* raw,unsigned bank,unsigned group){if(bank>=5||group>=13)return 0;auto* header=static_cast<unsigned char*>(raw)+list_offsets[bank]+group*0x18;return *reinterpret_cast<std::int32_t*>(header+8);}
game_stl::String* Gameplay_Texture_Name(void* raw,unsigned bank,unsigned group,int index){if(index>=0&&index<Gameplay_Texture_Count(raw,bank,group)){auto* header=static_cast<unsigned char*>(raw)+list_offsets[bank]+group*0x18;return *reinterpret_cast<game_stl::String**>(header)+index;}return Empty_Gameplay_Texture_Name();}
game_stl::String* Gameplay_Single_Texture_Name(void* raw,unsigned group,bool secondary){if(group<13){auto* record=static_cast<unsigned char*>(raw)+(secondary?0xe58:0xd20)+group*0x18;if(*reinterpret_cast<std::int32_t*>(record+8)==1)return *reinterpret_cast<game_stl::String**>(record);}return Empty_Gameplay_Texture_Name();}
void Replace_Gameplay_Texture(RefCountClass*& destination,RefCountClass* incoming){
 if(destination==incoming)return;if(incoming)incoming->AddRef();
 try{Release(destination);}catch(...){Release(incoming);throw;}destination=incoming;
}
void Clear_Gameplay_Texture_Bank(void* raw){
 auto& v=*static_cast<engine::graphics::Texture_References*>(raw);
 for(int i=0;i<v.Count;++i)if(v.Data[i]){Release(static_cast<RefCountClass*>(v.Data[i]));v.Data[i]=nullptr;}
 engine::graphics::Tidy_Texture_References(raw);
}
void Register_Gameplay_Removal_Callback(){auto& v=gameobject::Removal_Callbacks();auto fn=gameobject::Gameplay_UI_Removal_Callback();for(int i=0;i<v.Count;++i)if(v.Data[i]==fn)return;foundation::append_trivial_vector(reinterpret_cast<DynamicVectorClass<gameobject::Removal_Callback>*>(&v),fn);}
void Unregister_Gameplay_Removal_Callback(){auto& v=gameobject::Removal_Callbacks();auto fn=gameobject::Gameplay_UI_Removal_Callback();int out=0;for(int i=0;i<v.Count;++i)if(v.Data[i]!=fn)v.Data[out++]=v.Data[i];v.Count=out;}
void Load_Gameplay_Textures_From(void* raw,const Gameplay_Texture_Source& source){
 auto& ui=*static_cast<Textures*>(raw);auto* constants=engine::config::Game_Constants();
 auto* selection=static_cast<RefCountClass*>(source.Load(source.Context,"select_overlay.tga"));if(!selection)Debug_Printf("GamePlayUIClass::Init -- Unable to load texture '%s'\012","select_overlay.tga");Replace_Gameplay_Texture(ui.Selection,selection);
 auto& extra=*engine::config::Game_Constants_Field<game_stl::String,0x70>();Replace_Gameplay_Texture(ui.Extra,extra.Size?static_cast<RefCountClass*>(source.Load(source.Context,extra.c_str())):nullptr);
 Initialize_Gameplay_Fonts();
 for(unsigned group=0;group<13;++group){for(unsigned bank=0;bank<5;++bank)Load_Bank(ui.Banks[bank][group],constants,bank,group,source);
  Replace_Gameplay_Texture(ui.Primary[group],static_cast<RefCountClass*>(source.Load(source.Context,Gameplay_Single_Texture_Name(constants,group,false)->c_str())));
  Replace_Gameplay_Texture(ui.Secondary[group],static_cast<RefCountClass*>(source.Load(source.Context,Gameplay_Single_Texture_Name(constants,group,true)->c_str())));
 }
 Register_Gameplay_Removal_Callback();
}
void Load_Gameplay_Textures(void* raw){Load_Gameplay_Textures_From(raw,{nullptr,Load_Actual});}
Battle_Summary& Battle_Summary_Callback() noexcept {static constinit Battle_Summary callback=nullptr;return callback;}
}
