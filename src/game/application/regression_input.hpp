#pragma once
#include "game/application/development_session.hpp"
#include "game/simulation/random_state.hpp"
#include <deque>
#include <string>

namespace engine::application {
// Only opt-in game fixtures feed this journal. Never observe desktop input.
class Regression_Gesture {
 struct Edge {unsigned Frame,X,Y;};
 struct Data {unsigned Hero,Ability;Edge Click[4];};
 static_assert(sizeof(Data)==56);
 Data data{};
 unsigned origin=0;
 bool enabled=false;
public:
 bool Begin(unsigned frame,unsigned actor,unsigned ability){
  if(!development::Background()||development::Environment("EAW_FORK_LAND_REPLAY")!="1")return true;
  const auto path=development::Current().Root/"regression-gesture.bin";
  auto* file=_wfopen(path.c_str(),L"rb");
  if(!file)throw std::runtime_error("Missing private replay gesture");
  const bool valid=std::fread(&data,sizeof(data),1,file)==1&&std::fgetc(file)==EOF&&!std::ferror(file);
  std::fclose(file);
  if(!valid)throw std::runtime_error("Invalid private replay gesture");
  origin=frame;enabled=true;
  return actor==data.Hero&&ability==data.Ability;
 }
 // Restrict playback to the precise widget and legal ground or unit hit
 // just verified by the fixture. Never redirect a changed target.
 int Next(unsigned index,unsigned frame,LPARAM& point)const{
  if(!enabled)return 1;
  const auto& e=data.Click[index];
  if(e.X>=1280||e.Y>=720||e.Frame>1800||frame<origin||frame-origin>e.Frame||
     e.X!=LOWORD(point)||e.Y!=HIWORD(point))return -1;
  if(frame-origin<e.Frame)return 0;
  point=MAKELPARAM(e.X,e.Y);
  return 1;
 }
};

class Regression_Input {
 std::deque<std::string> events;
 unsigned start=0,last=0;
 std::string header;
 static bool Hash(const std::string& value){
  return value.size()==64&&value.find_first_not_of("0123456789abcdef")==std::string::npos;
 }
public:
 void Record(unsigned frame,const char* mode,unsigned selected,const char* action,const std::string& args){
  if(!development::Background())return;
  if(header.empty()){
   const auto engine=development::Environment("EAW_FORK_TRACE_ENGINE");
   const auto slot=development::Environment("EAW_FORK_TRACE_SLOT");
   if(engine.empty()&&slot.empty())return;
   if(!Hash(engine)||!Hash(slot))throw std::runtime_error("Invalid regression trace identities");
   header="{\"version\":1,\"engine\":\""+engine+"\",\"slot\":\""+slot+"\"}\r\n";
   start=last=frame;
  }
  if(frame<last)throw std::runtime_error("Regression input clock reversed");
  last=frame;
  // Fingerprint the synchronized RNG word without advancing it.
  std::uint32_t state=simulation::Random_State(),hash=2166136261u;
  for(int shift=0;shift<32;shift+=8)hash=(hash^((state>>shift)&255u))*16777619u;
  events.push_back(",\"frame\":"+std::to_string(frame-start)+",\"mode\":\""+mode+
   "\",\"selected\":["+(selected==0x3fffff?std::string():std::to_string(selected))+
   "],\"action\":\""+action+"\",\"args\":"+args+",\"rng\":\"fnv32-"+std::to_string(hash)+"\"}\r\n");
  if(events.size()>256)events.pop_front();
  std::string image=header;
  unsigned seq=0;
  for(const auto& row:events)image+="{\"seq\":"+std::to_string(seq++)+row;
  const auto path=development::Current().Root/"regression-input.jsonl";
  auto tmp=path;tmp+=".tmp";
  auto* file=_wfopen(tmp.c_str(),L"wb");
  if(!file)throw std::runtime_error("Cannot open regression trace");
  const bool wrote=std::fwrite(image.data(),1,image.size(),file)==image.size();
  if(std::fclose(file)||!wrote||!MoveFileExW(tmp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))
   throw std::runtime_error("Cannot publish regression trace");
 }
 void Mouse(unsigned frame,const char* mode,unsigned actor,unsigned ability,LPARAM point,bool down){
  Record(frame,mode,actor,"click","{\"x\":"+std::to_string(LOWORD(point))+
         ",\"y\":"+std::to_string(HIWORD(point))+",\"down\":"+(down?"true":"false")+
         ",\"id\":"+std::to_string(ability)+"}");
 }
};
}
