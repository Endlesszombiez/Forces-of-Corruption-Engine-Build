#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
#include <cstddef>
#include <cstring>
namespace engine::ui {
struct Cycle_Log_Line { game_stl::WString Text; float Color[4]; };
static_assert(sizeof(Cycle_Log_Line)==0x30);
static_assert(offsetof(Cycle_Log_Line,Text)==0&&offsetof(Cycle_Log_Line,Color)==0x20);
inline constexpr wchar_t Cycle_Log_Number_Format[]=L"%d";
inline void Destroy_Cycle_Log_Storage(game_stl::Vector<Cycle_Log_Line>& lines){
 if(lines.First){
  for(auto* line=lines.First;line!=lines.Last;++line)leaf::Tidy_WString_Member_Entry(&line->Text);
  game_stl::Free_Storage(&lines);
 }
}
struct Cycle_Log_State {
 game_stl::Vector<Cycle_Log_Line> Lines{};
 ~Cycle_Log_State(){Destroy_Cycle_Log_Storage(Lines);}
};
inline game_stl::Vector<Cycle_Log_Line>& Cycle_Log_Lines() noexcept {
 static constinit Cycle_Log_State owner;return owner.Lines;
}
inline void Clear_Cycle_Log(){
 auto& lines=Cycle_Log_Lines();
 for(auto* line=lines.First;line!=lines.Last;++line){tiny::Do_Nothing();leaf::Tidy_WString_Member_Entry(&line->Text);}
 lines.Last=lines.First;
}
inline void Shutdown_Cycle_Log(){Destroy_Cycle_Log_Storage(Cycle_Log_Lines());}
inline void Append_Cycle_Log_Line(const Cycle_Log_Line* value){
 auto* vector=&Cycle_Log_Lines();
 if(vector->Last==vector->End)leaf::Insert_Wide_Color_UF(vector,vector->Last,value);
 else{
  auto* target=vector->Last;
  target->Text.Pointer=nullptr;target->Text.Size=0;target->Text.Capacity=7;target->Text.Buffer[0]=0;
  Float4_Set_One(target->Color);
  leaf::Assign_Wide_Text_TC(&target->Text,value->Text.c_str(),value->Text.Size);
  std::memcpy(target->Color,value->Color,16);++vector->Last;
 }
}
}
